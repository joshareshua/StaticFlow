#include "staticflow/spsc_queue.hpp"
#include "spsc_queue_checks.hpp"

#include <atomic>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <memory>
#include <random>
#include <string>
#include <thread>
#include <vector>

#ifdef NDEBUG
#error "stress tests require assertions; configure a build without NDEBUG"
#endif

namespace {

struct Counted {
    static std::atomic<int> constructed;
    static std::atomic<int> destroyed;
    int value = 0;

    Counted() { constructed.fetch_add(1, std::memory_order_relaxed); }
    explicit Counted(int v) : value(v) {
        constructed.fetch_add(1, std::memory_order_relaxed);
    }
    Counted(const Counted& other) : value(other.value) {
        constructed.fetch_add(1, std::memory_order_relaxed);
    }
    Counted(Counted&& other) noexcept : value(other.value) {
        other.value = -1;
        constructed.fetch_add(1, std::memory_order_relaxed);
    }
    Counted& operator=(const Counted&) = default;
    Counted& operator=(Counted&&) = default;
    ~Counted() { destroyed.fetch_add(1, std::memory_order_relaxed); }
};

std::atomic<int> Counted::constructed{0};
std::atomic<int> Counted::destroyed{0};

template<typename Queue>
void run_fifo_seen(Queue& queue, int count, int producer_mode, int consumer_mode) {
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(120);
    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};
    std::vector<std::atomic<unsigned char>> seen(static_cast<std::size_t>(count));
    for (auto& slot : seen) {
        slot.store(0, std::memory_order_relaxed);
    }

    std::thread producer([&] {
        std::mt19937 rng(1);
        int next = 0;
        while (next < count) {
            if (producer_mode == 0 || (producer_mode == 2 && (next % 3) == 0)) {
                while (!queue.try_push(next)) {
                    if (std::chrono::steady_clock::now() >= deadline) {
                        timed_out.store(true);
                        return;
                    }
                    std::this_thread::yield();
                }
                ++next;
            } else {
                const int remain = count - next;
                const int want = remain < 8 ? remain : 8;
                std::vector<int> chunk(static_cast<std::size_t>(want));
                for (int i = 0; i < want; ++i) {
                    chunk[static_cast<std::size_t>(i)] = next + i;
                }
                std::size_t pushed = 0;
                while (pushed < static_cast<std::size_t>(want)) {
                    pushed += queue.try_push_batch(
                        chunk.begin() + static_cast<std::ptrdiff_t>(pushed),
                        chunk.end(),
                        static_cast<std::size_t>(want) - pushed);
                    if (pushed < static_cast<std::size_t>(want)) {
                        if (std::chrono::steady_clock::now() >= deadline) {
                            timed_out.store(true);
                            return;
                        }
                        std::this_thread::yield();
                    }
                }
                next += want;
            }
            if (producer_mode == 3 && (rng() % 7u) == 0u) {
                std::this_thread::yield();
            }
        }
    });

    std::thread consumer([&] {
        std::mt19937 rng(2);
        int expected = 0;
        while (expected < count) {
            if (consumer_mode == 0 || (consumer_mode == 2 && (expected % 2) == 0)) {
                int value = -1;
                if (!queue.try_pop(value)) {
                    if (std::chrono::steady_clock::now() >= deadline) {
                        timed_out.store(true);
                        return;
                    }
                    std::this_thread::yield();
                    continue;
                }
                if (value != expected || value < 0 || value >= count) {
                    mismatch.store(true);
                    return;
                }
                if (seen[static_cast<std::size_t>(value)].fetch_add(1) != 0) {
                    mismatch.store(true);
                    return;
                }
                ++expected;
            } else {
                const std::size_t consumed = queue.consume_batch(8, [&](int& value) {
                    if (value != expected || value < 0 || value >= count) {
                        mismatch.store(true);
                    } else if (seen[static_cast<std::size_t>(value)].fetch_add(1) != 0) {
                        mismatch.store(true);
                    }
                    ++expected;
                });
                if (consumed == 0) {
                    if (std::chrono::steady_clock::now() >= deadline) {
                        timed_out.store(true);
                        return;
                    }
                    std::this_thread::yield();
                }
                if (mismatch.load()) {
                    return;
                }
            }
            if (consumer_mode == 3 && (rng() % 5u) == 0u) {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();
    assert(!timed_out.load());
    assert(!mismatch.load());
    for (int i = 0; i < count; ++i) {
        assert(seen[static_cast<std::size_t>(i)].load() == 1);
    }
    int leftover = -1;
    assert(!queue.try_pop(leftover));
}

void test_correlated_payload(int count) {
    staticflow::spsc_queue<Correlated,
        staticflow::capacity<64>,
        staticflow::cached_index,
        staticflow::cache_aligned<128>> queue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(120);
    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};

    std::thread producer([&] {
        for (int i = 0; i < count; ++i) {
            Correlated item{static_cast<std::uint64_t>(i)};
            while (!queue.try_push(item)) {
                if (std::chrono::steady_clock::now() >= deadline) {
                    timed_out.store(true);
                    return;
                }
                std::this_thread::yield();
            }
        }
    });
    std::thread consumer([&] {
        for (int i = 0; i < count; ++i) {
            Correlated* live = nullptr;
            while ((live = queue.front()) == nullptr) {
                if (std::chrono::steady_clock::now() >= deadline) {
                    timed_out.store(true);
                    return;
                }
                std::this_thread::yield();
            }
            const auto expected = static_cast<std::uint64_t>(i);
            if (live->seq != expected || live->doubled != expected * 2
                || live->mixed != (expected ^ 0x9e3779b97f4a7c15ULL)) {
                mismatch.store(true);
                return;
            }
            queue.pop();
        }
    });
    producer.join();
    consumer.join();
    assert(!timed_out.load());
    assert(!mismatch.load());
}

void test_move_only(int count) {
    staticflow::spsc_queue<std::unique_ptr<int>, staticflow::capacity<32>> queue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(120);
    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};

    std::thread producer([&] {
        int next = 0;
        while (next < count) {
            std::vector<std::unique_ptr<int>> chunk;
            const int want = (count - next) < 4 ? (count - next) : 4;
            for (int i = 0; i < want; ++i) {
                chunk.push_back(std::make_unique<int>(next + i));
            }
            std::size_t pushed = 0;
            while (pushed < chunk.size()) {
                pushed += queue.try_push_batch(
                    std::make_move_iterator(chunk.begin() + static_cast<std::ptrdiff_t>(pushed)),
                    std::make_move_iterator(chunk.end()),
                    chunk.size() - pushed);
                if (pushed < chunk.size()) {
                    if (std::chrono::steady_clock::now() >= deadline) {
                        timed_out.store(true);
                        return;
                    }
                    std::this_thread::yield();
                }
            }
            next += want;
        }
    });
    std::thread consumer([&] {
        int expected = 0;
        while (expected < count) {
            const std::size_t consumed = queue.consume_batch(4, [&](std::unique_ptr<int>& value) {
                if (value == nullptr || *value != expected) {
                    mismatch.store(true);
                }
                ++expected;
            });
            if (consumed == 0) {
                if (std::chrono::steady_clock::now() >= deadline) {
                    timed_out.store(true);
                    return;
                }
                std::this_thread::yield();
            }
            if (mismatch.load()) {
                return;
            }
        }
    });
    producer.join();
    consumer.join();
    assert(!timed_out.load());
    assert(!mismatch.load());
}

void test_burst_and_rebuild(int bursts) {
    for (int burst = 0; burst < bursts; ++burst) {
        staticflow::spsc_queue<Counted, staticflow::capacity<8>> queue;
        for (int i = 0; i < 7; ++i) {
            assert(queue.try_emplace(burst * 7 + i));
        }
        assert(!queue.try_emplace(-1));
        for (int i = 0; i < 7; ++i) {
            Counted* live = queue.front();
            assert(live != nullptr);
            assert(live->value == burst * 7 + i);
            queue.pop();
        }
        assert(queue.front() == nullptr);
    }
    assert(Counted::constructed.load() == Counted::destroyed.load());
}

}  // namespace

int main() {
    using DefaultQueue = staticflow::spsc_queue<int, staticflow::capacity<64>>;
    using CachedQueue = staticflow::spsc_queue<int,
        staticflow::capacity<64>,
        staticflow::cached_index,
        staticflow::cache_aligned<128>>;
    using SeqQueue = staticflow::spsc_queue<int,
        staticflow::capacity<7>,
        staticflow::sequential_consistency,
        staticflow::batch<4>>;

    {
        DefaultQueue queue;
        run_fifo_seen(queue, 2'000'000, 0, 0);
        std::cout << "stress single-element 2000000 passed\n";
    }
    {
        CachedQueue queue;
        run_fifo_seen(queue, 2'000'000, 1, 1);
        std::cout << "stress batch 2000000 passed\n";
    }
    {
        CachedQueue queue;
        run_fifo_seen(queue, 1'000'000, 2, 2);
        std::cout << "stress mixed 1000000 passed\n";
    }
    {
        SeqQueue queue;
        run_fifo_seen(queue, 500'000, 3, 3);
        std::cout << "stress random yields 500000 passed\n";
    }
    {
        CachedQueue slow_producer;
        // Producer yields more often than the consumer.
        run_fifo_seen(slow_producer, 500'000, 3, 0);
        CachedQueue slow_consumer;
        run_fifo_seen(slow_consumer, 500'000, 0, 3);
        std::cout << "stress speed asymmetry passed\n";
    }

    test_correlated_payload(1'000'000);
    std::cout << "stress correlated payload 1000000 passed\n";
    test_move_only(500'000);
    std::cout << "stress move-only 500000 passed\n";
    test_burst_and_rebuild(2'000);
    std::cout << "stress rebuild passed\n";

    test_bursty_full_and_empty<CachedQueue>(2'000);
    std::cout << "all concurrent stress tests passed\n";
    return 0;
}
