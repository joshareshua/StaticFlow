#include "staticflow/mutex_queue.hpp"

#include <atomic>
#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <type_traits>

#ifdef NDEBUG
#error "mutex_queue tests require assertions; configure a build without NDEBUG"
#endif

static_assert(!std::is_copy_constructible_v<staticflow::mutex_queue<int, 4>>);
static_assert(!std::is_copy_assignable_v<staticflow::mutex_queue<int, 4>>);
static_assert(!std::is_move_constructible_v<staticflow::mutex_queue<int, 4>>);
static_assert(!std::is_move_assignable_v<staticflow::mutex_queue<int, 4>>);

void test_initial_empty_and_usable_capacity() {
    staticflow::mutex_queue<int, 4> queue;

    assert(queue.empty());
    assert(!queue.full());
    assert(queue.capacity() == 3);

    int observed = 42;
    const bool popped = queue.try_pop(observed);
    assert(!popped);
    assert(observed == 42);
}

void test_push_pop_and_fifo() {
    staticflow::mutex_queue<int, 4> queue;

    assert(queue.try_push(10));
    assert(!queue.empty());
    assert(queue.try_push(20));
    assert(queue.try_push(30));

    int value = 0;
    assert(queue.try_pop(value));
    assert(value == 10);
    assert(queue.try_pop(value));
    assert(value == 20);
    assert(queue.try_pop(value));
    assert(value == 30);
    assert(queue.empty());
}

void test_full_and_empty_rejection() {
    staticflow::mutex_queue<int, 4> queue;

    assert(queue.try_push(1));
    assert(queue.try_push(2));
    assert(queue.try_push(3));
    assert(queue.full());
    assert(!queue.try_push(9));
    assert(queue.full());

    int value = 0;
    assert(queue.try_pop(value));
    assert(value == 1);
    assert(queue.try_pop(value));
    assert(value == 2);
    assert(queue.try_pop(value));
    assert(value == 3);
    assert(queue.empty());

    const bool popped = queue.try_pop(value);
    assert(!popped);
    assert(value == 3);
}

void test_wraparound() {
    // Storage 5 is not a power of two. Usable capacity is 4.
    staticflow::mutex_queue<int, 5> queue;
    assert(queue.capacity() == 4);

    assert(queue.try_push(1));
    assert(queue.try_push(2));
    assert(queue.try_push(3));
    assert(queue.try_push(4));
    assert(queue.full());
    assert(!queue.try_push(99));

    int value = 0;
    assert(queue.try_pop(value));
    assert(value == 1);

    // tail_ sat on the last slot. This push wraps it to index 0.
    assert(queue.try_push(5));
    assert(queue.full());

    assert(queue.try_pop(value));
    assert(value == 2);
    assert(queue.try_pop(value));
    assert(value == 3);
    assert(queue.try_pop(value));
    assert(value == 4);
    assert(queue.try_pop(value));
    assert(value == 5);
    assert(queue.empty());
}

void test_string_elements() {
    staticflow::mutex_queue<std::string, 3> queue;
    assert(queue.capacity() == 2);

    const std::string alpha(64, 'a');
    const std::string beta(64, 'b');
    const std::string gamma(64, 'c');

    assert(queue.try_push(alpha));
    assert(queue.try_push(beta));
    assert(queue.full());
    assert(!queue.try_push(gamma));

    std::string value = "unchanged";
    assert(queue.try_pop(value));
    assert(value == alpha);

    assert(queue.try_push(gamma));
    assert(queue.full());

    assert(queue.try_pop(value));
    assert(value == beta);
    assert(queue.try_pop(value));
    assert(value == gamma);
    assert(queue.empty());

    const bool popped = queue.try_pop(value);
    assert(!popped);
    assert(value == gamma);
}

// Throws from copy assignment before it writes the destination.
// The queue's promise is the index invariant and an unlocked mutex after
// unwind. This particular type also leaves the destination unchanged because
// it throws first; arbitrary T is not required to do that.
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

void test_assignment_exception_releases_mutex() {
    staticflow::mutex_queue<Flaky, 4> queue;
    assert(queue.capacity() == 3);

    bool threw = false;
    try {
        queue.try_push(Flaky{0, true});
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
    assert(queue.empty());
    assert(!queue.full());

    assert(queue.try_push(Flaky{1, false}));
    assert(queue.try_push(Flaky{2, false}));
    assert(!queue.full());

    // A free slot remains, so try_push reaches assignment and the exception
    // is raised. A full queue would return false before assigning.
    threw = false;
    try {
        queue.try_push(Flaky{9, true});
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
    assert(!queue.full());

    // The failed push did not consume the reserved usable slot.
    assert(queue.try_push(Flaky{3, false}));
    assert(queue.full());

    Flaky value;
    assert(queue.try_pop(value));
    assert(value.n == 1);
    assert(!queue.full());

    // Pop assigns into value. A poisoned destination throws, head_ stays put,
    // and the same element must still be readable afterward.
    value.poison = true;
    threw = false;
    try {
        queue.try_pop(value);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);

    // operator= still sees poison on value, so recover through a new object.
    Flaky again;
    assert(queue.try_pop(again));
    assert(again.n == 2);
    assert(queue.try_pop(again));
    assert(again.n == 3);
    assert(queue.empty());

    // Same thread can lock again, so the mutex was released during unwind.
    assert(queue.try_push(Flaky{8, false}));
    assert(queue.try_pop(again));
    assert(again.n == 8);
    assert(queue.empty());
}

// Producer pushes 0 .. count-1. Consumer requires that exact FIFO sequence.
// A failed try_push / try_pop yields and retries. The deadline stops a broken
// queue from spinning forever; both threads leave before the queue is destroyed.
template<std::size_t Storage>
void test_concurrent_spsc(int count) {
    staticflow::mutex_queue<int, Storage> queue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(120);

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
        std::cerr << "concurrent test timed out: storage " << Storage
                  << " usable " << queue.capacity()
                  << " count " << count << "\n";
    }
    if (mismatch.load()) {
        std::cerr << "FIFO mismatch: storage " << Storage
                  << " expected " << bad_expected.load()
                  << " observed " << bad_observed.load() << "\n";
    }

    assert(!timed_out.load());
    assert(!mismatch.load());
    assert(queue.empty());

    std::cout << "spsc storage " << Storage
              << " usable " << queue.capacity()
              << " transferred " << count
              << " in " << elapsed_ms << " ms\n";
}

int main() {
    test_initial_empty_and_usable_capacity();
    test_push_pop_and_fifo();
    test_full_and_empty_rejection();
    test_wraparound();
    test_string_elements();
    test_assignment_exception_releases_mutex();
    test_concurrent_spsc<2>(1'000'000);
    test_concurrent_spsc<64>(1'000'000);

    std::cout << "all mutex_queue tests passed\n";
    return 0;
}
