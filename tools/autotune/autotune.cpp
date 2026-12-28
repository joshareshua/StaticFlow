#include "bench_runner.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

using staticflow::bench::Options;
using staticflow::bench::Payload;

struct Candidate {
    bool cached = false;
    int alignment = 0;  // 0 = unpadded
    bool sequential = false;
    std::size_t batch = 1;
    std::size_t usable = 1024;
    std::string name;
    double throughput = 0;
    double p99 = 0;
    double footprint = 0;
};

std::string candidate_name(const Candidate& c) {
    std::ostringstream out;
    out << (c.cached ? "cached" : "uncached")
        << "_align" << c.alignment
        << (c.sequential ? "_seq" : "_acqrel")
        << "_batch" << c.batch
        << "_usable" << c.usable;
    return out.str();
}

}  // namespace

#include <staticflow/spsc_queue.hpp>

namespace {

template<typename T, std::size_t Usable, bool Cached, int Align, bool Sequential, std::size_t Batch>
staticflow::bench::BenchResult evaluate(const Options& base) {
    constexpr std::size_t Storage = Usable + 1;
    Options opt = base;
    opt.capacity = Usable;
    opt.batch = Batch;
    opt.mode = Batch > 1 ? "batch" : "copy";
    if constexpr (Cached && Align == 0 && !Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::unpadded, staticflow::acquire_release,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (Cached && Align == 64 && !Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::cache_aligned<64>, staticflow::acquire_release,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (Cached && Align == 128 && !Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::cache_aligned<128>, staticflow::acquire_release,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (!Cached && Align == 0 && !Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::uncached_index, staticflow::unpadded, staticflow::acquire_release,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (!Cached && Align == 64 && !Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::uncached_index, staticflow::cache_aligned<64>, staticflow::acquire_release,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (!Cached && Align == 128 && !Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::uncached_index, staticflow::cache_aligned<128>, staticflow::acquire_release,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (Cached && Align == 0 && Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::unpadded, staticflow::sequential_consistency,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (Cached && Align == 64 && Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::cache_aligned<64>, staticflow::sequential_consistency,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (Cached && Align == 128 && Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::cache_aligned<128>, staticflow::sequential_consistency,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (!Cached && Align == 0 && Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::uncached_index, staticflow::unpadded, staticflow::sequential_consistency,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else if constexpr (!Cached && Align == 64 && Sequential) {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::uncached_index, staticflow::cache_aligned<64>, staticflow::sequential_consistency,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    } else {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::uncached_index, staticflow::cache_aligned<128>, staticflow::sequential_consistency,
            staticflow::batch<Batch>>;
        return staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt);
    }
}

template<typename T, std::size_t Usable, bool Cached, int Align, bool Sequential>
void add_batches(std::vector<Candidate>& out, const Options& base, int trials) {
    const std::size_t batches[] = {1, 2, 4, 8, 16, 32, 64};
    for (std::size_t batch : batches) {
        Candidate c;
        c.cached = Cached;
        c.alignment = Align;
        c.sequential = Sequential;
        c.batch = batch;
        c.usable = Usable;
        c.name = candidate_name(c);
        double thr = 0;
        double p99 = 0;
        double foot = 0;
        int ok_trials = 0;
        for (int t = 0; t < trials; ++t) {
            staticflow::bench::BenchResult result;
            if (batch == 1) {
                result = evaluate<T, Usable, Cached, Align, Sequential, 1>(base);
            } else if (batch == 2) {
                result = evaluate<T, Usable, Cached, Align, Sequential, 2>(base);
            } else if (batch == 4) {
                result = evaluate<T, Usable, Cached, Align, Sequential, 4>(base);
            } else if (batch == 8) {
                result = evaluate<T, Usable, Cached, Align, Sequential, 8>(base);
            } else if (batch == 16) {
                result = evaluate<T, Usable, Cached, Align, Sequential, 16>(base);
            } else if (batch == 32) {
                result = evaluate<T, Usable, Cached, Align, Sequential, 32>(base);
            } else {
                result = evaluate<T, Usable, Cached, Align, Sequential, 64>(base);
            }
            if (!result.ok) {
                continue;
            }
            thr += static_cast<double>(result.transferred) / result.seconds;
            p99 += result.latency.p99;
            foot = static_cast<double>(result.footprint);
            ++ok_trials;
        }
        if (ok_trials == 0) {
            continue;
        }
        c.throughput = thr / ok_trials;
        c.p99 = p99 / ok_trials;
        c.footprint = foot;
        out.push_back(c);
        std::cerr << "tuned candidate " << c.name
                  << " throughput=" << c.throughput
                  << " p99=" << c.p99 << "\n";
    }
}

template<typename T, std::size_t Usable>
void add_layout(std::vector<Candidate>& out, const Options& base, int trials) {
    add_batches<T, Usable, false, 0, false>(out, base, trials);
    add_batches<T, Usable, false, 64, false>(out, base, trials);
    add_batches<T, Usable, false, 128, false>(out, base, trials);
    add_batches<T, Usable, true, 0, false>(out, base, trials);
    add_batches<T, Usable, true, 64, false>(out, base, trials);
    add_batches<T, Usable, true, 128, false>(out, base, trials);
    add_batches<T, Usable, false, 0, true>(out, base, trials);
    add_batches<T, Usable, false, 64, true>(out, base, trials);
    add_batches<T, Usable, false, 128, true>(out, base, trials);
    add_batches<T, Usable, true, 0, true>(out, base, trials);
    add_batches<T, Usable, true, 64, true>(out, base, trials);
    add_batches<T, Usable, true, 128, true>(out, base, trials);
}

bool dominates(const Candidate& a, const Candidate& b) {
    const bool better_or_equal = a.throughput >= b.throughput && a.p99 <= b.p99 && a.footprint <= b.footprint;
    const bool strictly_better = a.throughput > b.throughput || a.p99 < b.p99 || a.footprint < b.footprint;
    return better_or_equal && strictly_better;
}

void write_config(const Candidate& best, const std::string& path) {
    std::ofstream out(path);
    out << "#pragma once\n\n";
    out << "#include <staticflow/spsc_queue.hpp>\n\n";
    out << "namespace staticflow {\n\n";
    out << "// Generated by tools/autotune. Do not edit by hand.\n";
    out << "inline constexpr bool tuned_cached = " << (best.cached ? "true" : "false") << ";\n";
    out << "inline constexpr std::size_t tuned_alignment = " << best.alignment << ";\n";
    out << "inline constexpr bool tuned_sequential = " << (best.sequential ? "true" : "false") << ";\n";
    out << "inline constexpr std::size_t tuned_batch = " << best.batch << ";\n\n";
    out << "template<typename T, std::size_t Storage>\n";
    out << "using tuned_queue = spsc_queue<\n";
    out << "    T,\n";
    out << "    capacity<Storage>";
    if (best.cached) {
        out << ",\n    cached_index";
    } else {
        out << ",\n    uncached_index";
    }
    if (best.alignment == 0) {
        out << ",\n    unpadded";
    } else {
        out << ",\n    cache_aligned<" << best.alignment << ">";
    }
    if (best.sequential) {
        out << ",\n    sequential_consistency";
    } else {
        out << ",\n    acquire_release";
    }
    out << ",\n    batch<" << best.batch << ">>;\n\n";
    out << "}  // namespace staticflow\n";
}

}  // namespace

int main(int argc, char** argv) {
    Options base;
    base.payload = 64;
    base.capacity = 1024;
    base.workload = "saturated";
    base.warmup_s = 0.03;
    base.measure_s = 0.08;
    int trials = 2;
    bool tune_capacity = false;
    std::string objective = "throughput";
    double p99_limit = 0;
    std::string raw_out = "results/raw/autotune.jsonl";
    std::string config_out = "include/staticflow/tuned_config.hpp";
    std::string summary_out = "results/processed/autotune_summary.json";

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        auto need = [&]() { return std::string(argv[++i]); };
        if (arg == "--capacity") base.capacity = static_cast<std::size_t>(std::stoul(need()));
        else if (arg == "--payload") base.payload = static_cast<std::size_t>(std::stoul(need()));
        else if (arg == "--workload") base.workload = need();
        else if (arg == "--warmup") base.warmup_s = std::stod(need());
        else if (arg == "--measure") base.measure_s = std::stod(need());
        else if (arg == "--trials") trials = std::stoi(need());
        else if (arg == "--tune-capacity") tune_capacity = true;
        else if (arg == "--objective") objective = need();
        else if (arg == "--p99-limit") p99_limit = std::stod(need());
        else if (arg == "--raw-out") raw_out = need();
        else if (arg == "--config-out") config_out = need();
        else if (arg == "--summary-out") summary_out = need();
    }

    const auto start = std::chrono::steady_clock::now();
    std::vector<Candidate> candidates;
    auto search = [&](auto payload_tag) {
        using T = decltype(payload_tag);
        if (tune_capacity) {
            add_layout<T, 64>(candidates, base, trials);
            add_layout<T, 1024>(candidates, base, trials);
            add_layout<T, 65536>(candidates, base, trials);
        } else if (base.capacity == 64) {
            add_layout<T, 64>(candidates, base, trials);
        } else if (base.capacity == 65536) {
            add_layout<T, 65536>(candidates, base, trials);
        } else {
            add_layout<T, 1024>(candidates, base, trials);
        }
    };
    if (base.payload == 8) search(Payload<8>{});
    else search(Payload<64>{});

    std::ofstream raw(raw_out);
    for (const Candidate& c : candidates) {
        raw << "{\"name\":\"" << c.name << "\",\"throughput\":" << c.throughput
            << ",\"p99\":" << c.p99 << ",\"footprint\":" << c.footprint
            << ",\"cached\":" << (c.cached ? "true" : "false")
            << ",\"alignment\":" << c.alignment
            << ",\"sequential\":" << (c.sequential ? "true" : "false")
            << ",\"batch\":" << c.batch
            << ",\"usable\":" << c.usable << "}\n";
    }

    std::vector<Candidate> pareto;
    for (const Candidate& c : candidates) {
        bool dominated = false;
        for (const Candidate& other : candidates) {
            if (dominates(other, c)) {
                dominated = true;
                break;
            }
        }
        if (!dominated) {
            pareto.push_back(c);
        }
    }

    Candidate best = candidates.front();
    for (const Candidate& c : candidates) {
        if (objective == "p99") {
            if (c.p99 < best.p99 || (c.p99 == best.p99 && c.throughput > best.throughput)) {
                best = c;
            }
        } else if (objective == "throughput_p99") {
            const bool c_ok = p99_limit <= 0 || c.p99 <= p99_limit;
            const bool best_ok = p99_limit <= 0 || best.p99 <= p99_limit;
            if (c_ok && (!best_ok || c.throughput > best.throughput)) {
                best = c;
            }
        } else if (objective == "footprint") {
            const bool c_ok = c.throughput >= 0.9 * best.throughput;
            if (c.footprint < best.footprint && c_ok) {
                best = c;
            }
        } else if (c.throughput > best.throughput) {
            best = c;
        }
    }

    write_config(best, config_out);
    const auto stop = std::chrono::steady_clock::now();
    const double seconds = std::chrono::duration<double>(stop - start).count();

    std::ofstream summary(summary_out);
    summary << "{\n"
            << "  \"objective\": \"" << objective << "\",\n"
            << "  \"search_space\": " << candidates.size() << ",\n"
            << "  \"trials_per_candidate\": " << trials << ",\n"
            << "  \"tune_capacity\": " << (tune_capacity ? "true" : "false") << ",\n"
            << "  \"duration_s\": " << seconds << ",\n"
            << "  \"selected\": \"" << best.name << "\",\n"
            << "  \"selected_throughput\": " << best.throughput << ",\n"
            << "  \"selected_p99_ns\": " << best.p99 << ",\n"
            << "  \"pareto_count\": " << pareto.size() << ",\n"
            << "  \"pareto\": [";
    for (std::size_t i = 0; i < pareto.size(); ++i) {
        if (i) summary << ", ";
        summary << "\"" << pareto[i].name << "\"";
    }
    summary << "]\n}\n";

    std::cout << "selected " << best.name << " in " << seconds << " s, search_space="
              << candidates.size() << "\n";
    return candidates.empty() ? 1 : 0;
}
