#include "staticflow/spsc_queue_seq_cst.hpp"

#include <atomic>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <type_traits>

#ifdef NDEBUG
#error "spsc_queue_seq_cst tests require assertions; configure a build without NDEBUG"
#endif

static_assert(!std::is_copy_constructible_v<staticflow::spsc_queue_seq_cst<int, 4>>);
static_assert(!std::is_copy_assignable_v<staticflow::spsc_queue_seq_cst<int, 4>>);
static_assert(!std::is_move_constructible_v<staticflow::spsc_queue_seq_cst<int, 4>>);
static_assert(!std::is_move_assignable_v<staticflow::spsc_queue_seq_cst<int, 4>>);

void test_initial_empty_rejection() {
    staticflow::spsc_queue_seq_cst<int, 4> queue;
    int observed = 42;
    const bool popped = queue.try_pop(observed);
    assert(!popped);
    assert(observed == 42);
    assert(queue.capacity() == 3);
}

template<std::size_t Storage>
void test_capacity_full_fifo_and_wrap() {
    staticflow::spsc_queue_seq_cst<int, Storage> queue;
    assert(queue.capacity() == Storage - 1);

    std::size_t pushed = 0;
    while (queue.try_push(static_cast<int>(pushed))) {
        ++pushed;
    }
    assert(pushed == queue.capacity());
    assert(!queue.try_push(-1));

    for (std::size_t i = 0; i < pushed; ++i) {
        int value = -1;
        const bool popped = queue.try_pop(value);
        assert(popped);
        assert(value == static_cast<int>(i));
    }

    int leftover = 7;
    const bool popped = queue.try_pop(leftover);
    assert(!popped);
    assert(leftover == 7);

    // Fill and drain repeatedly. The second lap writes the slot after the
    // first drain, which is past the end of the array for every Storage here,
    // so tail_ wraps. Later laps reuse slots.
    int next_in = 0;
    int next_out = 0;
    for (int lap = 0; lap < 40; ++lap) {
        std::size_t n = 0;
        while (queue.try_push(next_in)) {
            ++next_in;
            ++n;
        }
        assert(n == queue.capacity());
        assert(!queue.try_push(-1));

        while (true) {
            int value = -1;
            if (!queue.try_pop(value)) {
                break;
            }
            assert(value == next_out);
            ++next_out;
        }
    }
    assert(next_in == next_out);
}

void test_string_elements() {
    staticflow::spsc_queue_seq_cst<std::string, 3> queue;
    assert(queue.capacity() == 2);

    const std::string alpha(64, 'a');
    const std::string beta(64, 'b');
    const std::string gamma(64, 'c');

    assert(queue.try_push(alpha));
    assert(queue.try_push(beta));
    assert(!queue.try_push(gamma));

    std::string value = "unchanged";
    assert(queue.try_pop(value));
    assert(value == alpha);
    assert(queue.try_push(gamma));
    assert(queue.try_pop(value));
    assert(value == beta);
    assert(queue.try_pop(value));
    assert(value == gamma);

    const bool popped = queue.try_pop(value);
    assert(!popped);
    assert(value == gamma);
}

// Throws before it writes the destination. Index preservation is the queue's
// guarantee. This type also leaves the destination unchanged because it throws
// first; arbitrary T does not have to.
struct Flaky {
    int n = 0;
    bool poison = false;

    Flaky() = default;
    Flaky(int value, bool is_poison) : n(value), poison(is_poison) {}
    Flaky(const Flaky&) = default;

    Flaky& operator=(const Flaky& other) {
        if (poison || other.poison) {
            throw std::runtime_error("flaky assignment");
        }
        n = other.n;
        poison = false;
        return *this;
    }
};

void test_assignment_exception_preserves_indices() {
    staticflow::spsc_queue_seq_cst<Flaky, 4> queue;

    bool threw = false;
    try {
        queue.try_push(Flaky{0, true});
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);

    Flaky untouched;
    untouched.n = 5;
    const bool popped_empty = queue.try_pop(untouched);
    assert(!popped_empty);
    assert(untouched.n == 5);

    assert(queue.try_push(Flaky{1, false}));
    assert(queue.try_push(Flaky{2, false}));

    threw = false;
    try {
        queue.try_push(Flaky{9, true});
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);

    // The failed push did not publish a slot. One usable slot remains.
    assert(queue.try_push(Flaky{3, false}));
    assert(!queue.try_push(Flaky{4, false}));

    Flaky value;
    assert(queue.try_pop(value));
    assert(value.n == 1);

    value.poison = true;
    threw = false;
    try {
        queue.try_pop(value);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);

    Flaky again;
    assert(queue.try_pop(again));
    assert(again.n == 2);
    assert(queue.try_pop(again));
    assert(again.n == 3);

    const bool drained = queue.try_pop(again);
    assert(!drained);
    assert(again.n == 3);
}

struct Correlated {
    std::uint64_t seq = 0;
    std::uint64_t doubled = 0;
    std::uint64_t mixed = 0;

    Correlated() = default;
    explicit Correlated(std::uint64_t i)
        : seq(i)
        , doubled(i * 2)
        , mixed(i ^ 0x9e3779b97f4a7c15ULL) {}
};

template<std::size_t Storage>
void test_concurrent_ints(int count) {
    staticflow::spsc_queue_seq_cst<int, Storage> queue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(60);

    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};
    std::atomic<int> bad_expected{-1};
    std::atomic<int> bad_observed{-1};

    const auto started = std::chrono::steady_clock::now();

    std::thread producer([&] {
        for (int i = 0; i < count; ++i) {
            while (!queue.try_push(i)) {
                if (mismatch.load()) {
                    return;
                }
                if (std::chrono::steady_clock::now() >= deadline) {
                    timed_out.store(true);
                    return;
                }
                std::this_thread::yield();
            }
        }
    });

    std::thread consumer([&] {
        for (int expected = 0; expected < count; ++expected) {
            int value = -1;
            while (!queue.try_pop(value)) {
                if (std::chrono::steady_clock::now() >= deadline) {
                    timed_out.store(true);
                    return;
                }
                std::this_thread::yield();
            }
            if (value != expected) {
                bad_expected.store(expected);
                bad_observed.store(value);
                mismatch.store(true);
                return;
            }
        }
    });

    producer.join();
    consumer.join();

    const auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - started).count();

    if (timed_out.load()) {
        std::cerr << "int spsc timed out: storage " << Storage
                  << " count " << count << "\n";
    }
    if (mismatch.load()) {
        std::cerr << "int spsc mismatch: storage " << Storage
                  << " expected " << bad_expected.load()
                  << " observed " << bad_observed.load() << "\n";
    }

    assert(!timed_out.load());
    assert(!mismatch.load());

    int leftover = -1;
    const bool extra = queue.try_pop(leftover);
    assert(!extra);
    assert(leftover == -1);

    std::cout << "spsc seq_cst ints storage " << Storage
              << " usable " << queue.capacity()
              << " transferred " << count
              << " in " << elapsed_ms << " ms\n";
}

void test_concurrent_payload() {
    constexpr int count = 1'000'000;
    staticflow::spsc_queue_seq_cst<Correlated, 64> queue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(60);

    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};
    std::atomic<std::uint64_t> bad_seq{0};
    std::atomic<std::uint64_t> bad_doubled{0};
    std::atomic<std::uint64_t> bad_mixed{0};

    const auto started = std::chrono::steady_clock::now();

    std::thread producer([&] {
        for (int i = 0; i < count; ++i) {
            const Correlated item{static_cast<std::uint64_t>(i)};
            while (!queue.try_push(item)) {
                if (mismatch.load()) {
                    return;
                }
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
            Correlated value;
            while (!queue.try_pop(value)) {
                if (std::chrono::steady_clock::now() >= deadline) {
                    timed_out.store(true);
                    return;
                }
                std::this_thread::yield();
            }
            const auto expected = static_cast<std::uint64_t>(i);
            if (value.seq != expected || value.doubled != expected * 2
                || value.mixed != (expected ^ 0x9e3779b97f4a7c15ULL)) {
                bad_seq.store(value.seq);
                bad_doubled.store(value.doubled);
                bad_mixed.store(value.mixed);
                mismatch.store(true);
                return;
            }
        }
    });

    producer.join();
    consumer.join();

    const auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - started).count();

    if (timed_out.load()) {
        std::cerr << "payload spsc timed out\n";
    }
    if (mismatch.load()) {
        std::cerr << "payload mismatch seq " << bad_seq.load()
                  << " doubled " << bad_doubled.load()
                  << " mixed " << bad_mixed.load() << "\n";
    }

    assert(!timed_out.load());
    assert(!mismatch.load());

    Correlated leftover;
    leftover.seq = 99;
    const bool extra = queue.try_pop(leftover);
    assert(!extra);
    assert(leftover.seq == 99);

    std::cout << "spsc seq_cst payload storage 64 transferred " << count
              << " in " << elapsed_ms << " ms\n";
}

void test_concurrent_strings() {
    constexpr int count = 100'000;
    staticflow::spsc_queue_seq_cst<std::string, 8> queue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};

    std::thread producer([&] {
        for (int i = 0; i < count; ++i) {
            const std::string item = std::to_string(i) + std::string(48, 'x');
            while (!queue.try_push(item)) {
                if (mismatch.load()) {
                    return;
                }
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
            std::string value;
            while (!queue.try_pop(value)) {
                if (std::chrono::steady_clock::now() >= deadline) {
                    timed_out.store(true);
                    return;
                }
                std::this_thread::yield();
            }
            const std::string expected = std::to_string(i) + std::string(48, 'x');
            if (value != expected) {
                mismatch.store(true);
                return;
            }
        }
    });

    producer.join();
    consumer.join();
    assert(!timed_out.load());
    assert(!mismatch.load());
    std::cout << "spsc seq_cst strings transferred " << count << "\n";
}

int main() {
    std::atomic<std::size_t> probe{0};
    std::cout << "atomic<size_t> is_always_lock_free="
              << std::atomic<std::size_t>::is_always_lock_free
              << " is_lock_free=" << probe.is_lock_free() << "\n";

    test_initial_empty_rejection();
    test_capacity_full_fifo_and_wrap<2>();
    test_capacity_full_fifo_and_wrap<3>();
    test_capacity_full_fifo_and_wrap<5>();
    test_capacity_full_fifo_and_wrap<64>();
    test_capacity_full_fifo_and_wrap<1024>();
    test_string_elements();
    test_assignment_exception_preserves_indices();

    // Yield retries are a correctness harness, not a latency benchmark.
    // Storage 2 is repeated because it forces a full and empty transition
    // on every element.
    test_concurrent_ints<2>(1'000'000);
    test_concurrent_ints<2>(1'000'000);
    test_concurrent_ints<2>(1'000'000);
    test_concurrent_ints<3>(1'000'000);
    test_concurrent_ints<5>(1'000'000);
    test_concurrent_ints<64>(1'000'000);
    test_concurrent_ints<1024>(1'000'000);
    test_concurrent_payload();
    test_concurrent_strings();

    std::cout << "all spsc_queue_seq_cst tests passed\n";
    return 0;
}
