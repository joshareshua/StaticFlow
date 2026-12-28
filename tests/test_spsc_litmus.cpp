#include <atomic>
#include <cstdint>
#include <iostream>
#include <thread>

#ifdef NDEBUG
#error "litmus tests require assertions; configure a build without NDEBUG"
#endif

namespace {

struct alignas(128) Slot {
    std::atomic<int> flag{0};
    int data = 0;
};

int run_mp(bool release_publish, bool acquire_observe, int iterations) {
    Slot slot;
    std::atomic<int> start{0};
    std::atomic<int> done{0};
    int bad = 0;

    std::thread producer([&] {
        for (int i = 1; i <= iterations; ++i) {
            while (start.load(std::memory_order_acquire) != i) {
            }
            slot.data = i;
            slot.flag.store(i, release_publish
                ? std::memory_order_release
                : std::memory_order_relaxed);
            done.store(i, std::memory_order_release);
        }
    });

    std::thread consumer([&] {
        for (int i = 1; i <= iterations; ++i) {
            slot.flag.store(0, std::memory_order_relaxed);
            slot.data = 0;
            start.store(i, std::memory_order_release);
            int observed = 0;
            while ((observed = slot.flag.load(acquire_observe
                ? std::memory_order_acquire
                : std::memory_order_relaxed)) != i) {
            }
            if (slot.data != i) {
                ++bad;
            }
            while (done.load(std::memory_order_acquire) != i) {
            }
        }
    });

    producer.join();
    consumer.join();
    return bad;
}

int run_reclaim(bool release_reclaim, bool acquire_observe, int iterations) {
    Slot slot;
    std::atomic<int> start{0};
    std::atomic<int> consumed{0};
    int bad = 0;

    std::thread consumer([&] {
        for (int i = 1; i <= iterations; ++i) {
            while (start.load(std::memory_order_acquire) != i) {
            }
            const int seen = slot.data;
            if (seen != i) {
                ++bad;
            }
            slot.flag.store(i, release_reclaim
                ? std::memory_order_release
                : std::memory_order_relaxed);
            consumed.store(i, std::memory_order_release);
        }
    });

    std::thread producer([&] {
        for (int i = 1; i <= iterations; ++i) {
            slot.data = i;
            start.store(i, std::memory_order_release);
            int observed = 0;
            while ((observed = slot.flag.load(acquire_observe
                ? std::memory_order_acquire
                : std::memory_order_relaxed)) != i) {
            }
            // After observing reclamation, the producer is allowed to reuse
            // the slot. A stale observation of the previous payload is a
            // publication/reclamation failure for this handshake.
            while (consumed.load(std::memory_order_acquire) != i) {
            }
        }
    });

    producer.join();
    consumer.join();
    return bad;
}

}  // namespace

#if defined(__has_feature)
#  if __has_feature(thread_sanitizer)
#    define STATICFLOW_TSAN 1
#  endif
#endif

int main() {
    constexpr int iterations = 200'000;

#ifdef STATICFLOW_TSAN
    const int weak_publish = 0;
    const int weak_reclaim = 0;
    std::cout << "TSan build skips intentional relaxed-race litmus controls\n";
#else
    const int weak_publish = run_mp(false, false, iterations);
    const int weak_reclaim = run_reclaim(false, false, iterations);
#endif
    const int correct_publish = run_mp(true, true, iterations);
    const int correct_reclaim = run_reclaim(true, true, iterations);

    std::cout << "litmus iterations=" << iterations << "\n";
    std::cout << "relaxed publication stale observations=" << weak_publish << "\n";
    std::cout << "release/acquire publication stale observations=" << correct_publish << "\n";
    std::cout << "relaxed reclamation stale observations=" << weak_reclaim << "\n";
    std::cout << "release/acquire reclamation stale observations=" << correct_reclaim << "\n";

    if (correct_publish != 0 || correct_reclaim != 0) {
        std::cerr << "correct acquire/release litmus observed a stale payload\n";
        return 1;
    }

    std::cout << "hardware litmus completed; absence of a weak outcome is not a proof\n";
    std::cout << "all litmus checks passed\n";
    return 0;
}
