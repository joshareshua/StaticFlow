#pragma once

#include "adapters.hpp"
#include "clock.hpp"
#include "payload.hpp"
#include "thread_place.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <ctime>
#include <thread>
#include <vector>

namespace staticflow::bench {

struct Options {
    std::string impl = "staticflow_default";
    std::string workload = "saturated";
    std::string mode = "copy";
    std::string out;
    std::size_t payload = 64;
    std::size_t capacity = 1024;
    std::size_t batch = 1;
    int trial = 0;
    double warmup_s = 0.05;
    double measure_s = 0.20;
    std::uint64_t seed = 1;
};

struct SampleStats {
    double p50 = 0;
    double p95 = 0;
    double p99 = 0;
    double p999 = 0;
    double max = 0;
};

inline SampleStats percentiles(std::vector<double>& values) {
    SampleStats stats;
    if (values.empty()) {
        return stats;
    }
    std::sort(values.begin(), values.end());
    auto at = [&](double q) {
        const double idx = q * static_cast<double>(values.size() - 1);
        return values[static_cast<std::size_t>(idx)];
    };
    stats.p50 = at(0.50);
    stats.p95 = at(0.95);
    stats.p99 = at(0.99);
    stats.p999 = at(0.999);
    stats.max = values.back();
    return stats;
}

inline double thread_cpu_seconds() {
    timespec ts{};
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts);
    return static_cast<double>(ts.tv_sec) + 1e-9 * static_cast<double>(ts.tv_nsec);
}

struct BenchResult {
    std::uint64_t transferred = 0;
    std::uint64_t push_fail = 0;
    std::uint64_t pop_fail = 0;
    std::uint64_t retries = 0;
    double seconds = 0;
    double producer_cpu = 0;
    double consumer_cpu = 0;
    std::size_t footprint = 0;
    std::size_t usable = 0;
    SampleStats latency;
    bool ok = true;
    std::string error;
};

template<typename Adapter, typename T>
bool pop_copy_or_inplace(Adapter& adapter, T& value, const Options& opt) {
    if (opt.mode == "inplace") {
        if constexpr (Adapter::has_inplace) {
            T* front = adapter.front();
            if (front == nullptr) {
                return false;
            }
            value = *front;
            adapter.pop();
            return true;
        }
    }
    return adapter.try_pop(value);
}

template<typename Adapter, typename T>
BenchResult run_adapter(const Options& opt) {
    Adapter adapter(opt.capacity);
    BenchResult result;
    result.footprint = adapter.footprint();
    result.usable = adapter.capacity();

    std::vector<std::uint64_t> stamps(opt.capacity * 2 + 8, 0);
    std::atomic<bool> start{false};
    std::atomic<bool> stop{false};
    std::atomic<bool> measuring{false};
    std::atomic<std::uint64_t> produced{0};
    std::atomic<std::uint64_t> consumed{0};
    std::atomic<std::uint64_t> push_fail{0};
    std::atomic<std::uint64_t> pop_fail{0};
    std::atomic<bool> mismatch{false};

    const bool latency_sensitive = opt.workload == "latency";
    const std::uint64_t interval_ns = 20000;
    std::vector<double> latencies;
    latencies.reserve(100000);

    std::thread producer([&] {
        place_current_thread(1);
        while (!start.load(std::memory_order_acquire)) {
        }
        const double cpu0 = thread_cpu_seconds();
        std::uint64_t seq = 0;
        std::uint64_t intended = now_ns();
        std::uint64_t burst_left = 32;
        while (!stop.load(std::memory_order_relaxed) && !mismatch.load(std::memory_order_relaxed)) {
            if (latency_sensitive && now_ns() < intended) {
                continue;
            }
            const bool use_batch = (opt.mode == "batch" && opt.batch > 1)
                || (opt.workload == "mixed" && (seq / 8) % 2 == 1);
            const std::size_t batch = use_batch ? std::max<std::size_t>(opt.batch, 2) : 1;
            std::array<T, 64> block{};
            const std::size_t want = std::min(batch, block.size());
            for (std::size_t i = 0; i < want; ++i) {
                block[i].fill(seq + i);
            }
            std::size_t n = 0;
            if (want == 1) {
                n = adapter.try_push(block[0]) ? 1 : 0;
            } else if constexpr (Adapter::has_batch) {
                n = adapter.try_push_batch(block.begin(), block.begin() + static_cast<std::ptrdiff_t>(want), want);
            } else {
                for (std::size_t i = 0; i < want; ++i) {
                    if (!adapter.try_push(block[i])) {
                        break;
                    }
                    ++n;
                }
            }
            if (n == 0) {
                if (measuring.load(std::memory_order_relaxed)) {
                    push_fail.fetch_add(1, std::memory_order_relaxed);
                }
                continue;
            }
            const std::uint64_t stamp = latency_sensitive ? intended : now_ns();
            for (std::size_t i = 0; i < n; ++i) {
                stamps[static_cast<std::size_t>((seq + i) % stamps.size())] = stamp;
            }
            seq += n;
            produced.store(seq, std::memory_order_release);
            if (latency_sensitive) {
                intended += interval_ns * n;
            }
            if (opt.workload == "consumer_faster") {
                std::this_thread::yield();
            }
            if (opt.workload == "bursty") {
                if (burst_left <= n) {
                    std::this_thread::sleep_for(std::chrono::microseconds(20));
                    burst_left = 32;
                } else {
                    burst_left -= n;
                }
            }
        }
        result.producer_cpu = thread_cpu_seconds() - cpu0;
    });

    std::thread consumer([&] {
        place_current_thread(2);
        while (!start.load(std::memory_order_acquire)) {
        }
        const double cpu0 = thread_cpu_seconds();
        std::uint64_t seq = 0;
        while (!mismatch.load(std::memory_order_relaxed)) {
            const bool draining = stop.load(std::memory_order_acquire);
            if (draining && seq >= produced.load(std::memory_order_acquire)) {
                break;
            }
            const bool use_batch = (opt.mode == "batch" && opt.batch > 1)
                || (opt.workload == "mixed" && (seq / 8) % 2 == 1);
            bool got = false;
            if (use_batch) {
                const std::size_t want = std::max<std::size_t>(opt.batch, 2);
                if constexpr (Adapter::has_batch) {
                    const std::size_t n = adapter.consume_batch(want, [&](T& element) {
                        if (!element.valid(seq)) {
                            mismatch.store(true, std::memory_order_relaxed);
                            return;
                        }
                        if (measuring.load(std::memory_order_relaxed) && latencies.size() < 100000) {
                            const std::uint64_t now = now_ns();
                            const std::uint64_t stamp = stamps[static_cast<std::size_t>(seq % stamps.size())];
                            if (now >= stamp) {
                                latencies.push_back(static_cast<double>(now - stamp));
                            }
                        }
                        ++seq;
                    });
                    got = n != 0;
                } else {
                    T value;
                    got = pop_copy_or_inplace(adapter, value, opt);
                    if (got) {
                        if (!value.valid(seq)) {
                            mismatch.store(true, std::memory_order_relaxed);
                        } else {
                            if (measuring.load(std::memory_order_relaxed) && latencies.size() < 100000) {
                                const std::uint64_t now = now_ns();
                                const std::uint64_t stamp = stamps[static_cast<std::size_t>(seq % stamps.size())];
                                if (now >= stamp) {
                                    latencies.push_back(static_cast<double>(now - stamp));
                                }
                            }
                            ++seq;
                        }
                    }
                }
            } else {
                T value;
                got = pop_copy_or_inplace(adapter, value, opt);
                if (got) {
                    if (!value.valid(seq)) {
                        mismatch.store(true, std::memory_order_relaxed);
                    } else {
                        if (measuring.load(std::memory_order_relaxed) && latencies.size() < 100000) {
                            const std::uint64_t now = now_ns();
                            const std::uint64_t stamp = stamps[static_cast<std::size_t>(seq % stamps.size())];
                            if (now >= stamp) {
                                latencies.push_back(static_cast<double>(now - stamp));
                            }
                        }
                        ++seq;
                    }
                }
            }
            if (!got) {
                if (measuring.load(std::memory_order_relaxed)) {
                    pop_fail.fetch_add(1, std::memory_order_relaxed);
                }
                if (draining) {
                    std::this_thread::yield();
                }
                continue;
            }
            consumed.store(seq, std::memory_order_release);
            if (opt.workload == "producer_faster") {
                std::this_thread::yield();
            }
        }
        result.consumer_cpu = thread_cpu_seconds() - cpu0;
    });

    start.store(true, std::memory_order_release);
    std::this_thread::sleep_for(std::chrono::duration<double>(opt.warmup_s));
    const std::uint64_t consumed0 = consumed.load(std::memory_order_acquire);
    push_fail.store(0, std::memory_order_relaxed);
    pop_fail.store(0, std::memory_order_relaxed);
    measuring.store(true, std::memory_order_release);
    const auto measure_start = clock::now();
    std::this_thread::sleep_for(std::chrono::duration<double>(opt.measure_s));
    measuring.store(false, std::memory_order_release);
    const auto measure_stop = clock::now();
    const std::uint64_t consumed1 = consumed.load(std::memory_order_acquire);
    stop.store(true, std::memory_order_release);
    producer.join();
    consumer.join();

    result.seconds = std::chrono::duration<double>(measure_stop - measure_start).count();
    result.transferred = consumed1 - consumed0;
    result.push_fail = push_fail.load(std::memory_order_relaxed);
    result.pop_fail = pop_fail.load(std::memory_order_relaxed);
    result.retries = result.push_fail + result.pop_fail;
    result.latency = percentiles(latencies);
    if (mismatch.load(std::memory_order_relaxed)) {
        result.ok = false;
        result.error = "payload mismatch";
    } else if (result.transferred == 0) {
        result.ok = false;
        result.error = "no elements transferred";
    }
    return result;
}

inline int emit_json(const Options& opt, const BenchResult& result, double clock_overhead) {
    const double throughput = result.seconds > 0
        ? static_cast<double>(result.transferred) / result.seconds
        : 0;
    const double cpu = result.seconds > 0
        ? (result.producer_cpu + result.consumer_cpu) / result.seconds
        : 0;
    std::ostream* out = &std::cout;
    std::ofstream file;
    if (!opt.out.empty()) {
        file.open(opt.out);
        out = &file;
    }
    *out << "{"
         << "\"impl\":\"" << opt.impl << "\","
         << "\"workload\":\"" << opt.workload << "\","
         << "\"mode\":\"" << opt.mode << "\","
         << "\"payload\":" << opt.payload << ","
         << "\"capacity\":" << opt.capacity << ","
         << "\"usable_capacity\":" << result.usable << ","
         << "\"batch\":" << opt.batch << ","
         << "\"trial\":" << opt.trial << ","
         << "\"seed\":" << opt.seed << ","
         << "\"ok\":" << (result.ok ? "true" : "false") << ","
         << "\"error\":\"" << result.error << "\","
         << "\"transferred\":" << result.transferred << ","
         << "\"seconds\":" << result.seconds << ","
         << "\"throughput_msgs_s\":" << throughput << ","
         << "\"push_fail\":" << result.push_fail << ","
         << "\"pop_fail\":" << result.pop_fail << ","
         << "\"retries\":" << result.retries << ","
         << "\"latency_p50_ns\":" << result.latency.p50 << ","
         << "\"latency_p95_ns\":" << result.latency.p95 << ","
         << "\"latency_p99_ns\":" << result.latency.p99 << ","
         << "\"latency_p999_ns\":" << result.latency.p999 << ","
         << "\"latency_max_ns\":" << result.latency.max << ","
         << "\"cpu_utilization\":" << cpu << ","
         << "\"producer_cpu_s\":" << result.producer_cpu << ","
         << "\"consumer_cpu_s\":" << result.consumer_cpu << ","
         << "\"footprint_bytes\":" << result.footprint << ","
         << "\"clock_overhead_ns\":" << clock_overhead << ","
         << "\"cycles_per_element\":null,"
         << "\"instructions_per_element\":null,"
         << "\"cache_misses\":null"
         << "}\n";
    return result.ok ? 0 : 1;
}

}  // namespace staticflow::bench
