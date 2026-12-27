#pragma once

#include <atomic>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

#ifdef NDEBUG
#error "spsc queue checks require assertions; configure a build without NDEBUG"
#endif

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

template<typename Queue>
void test_initial_empty_rejection() {
    Queue queue;
    int observed = 42;
    const bool popped = queue.try_pop(observed);
    assert(!popped);
    assert(observed == 42);
}

template<typename Queue>
void test_capacity_full_fifo_and_wrap() {
    Queue queue;
    assert(queue.capacity() >= 1);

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

template<typename Queue>
void test_string_elements() {
    Queue queue;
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

template<typename Queue>
void test_assignment_exception_preserves_indices() {
    Queue queue;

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

template<typename Queue>
void run_int_transfer(Queue& queue, int count, int producer_yield_every, int consumer_yield_every) {
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};
    std::atomic<int> bad_expected{-1};
    std::atomic<int> bad_observed{-1};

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
            if (producer_yield_every > 0 && (i % producer_yield_every) == 0) {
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
            if (consumer_yield_every > 0 && (expected % consumer_yield_every) == 0) {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();

    if (timed_out.load() || mismatch.load()) {
        std::cerr << "transfer failed expected " << bad_expected.load()
                  << " observed " << bad_observed.load() << "\n";
    }
    assert(!timed_out.load());
    assert(!mismatch.load());

    int leftover = -1;
    const bool extra = queue.try_pop(leftover);
    assert(!extra);
    assert(leftover == -1);
}

template<typename Queue>
void test_concurrent_ints(int count) {
    Queue queue;
    run_int_transfer(queue, count, 0, 0);
}

template<typename Queue>
void test_uneven_speeds(int count) {
    Queue slow_producer;
    run_int_transfer(slow_producer, count, 1, 0);

    Queue slow_consumer;
    run_int_transfer(slow_consumer, count, 0, 1);
}

template<typename Queue>
void test_bursty_full_and_empty(int bursts) {
    Queue queue;
    const int burst = static_cast<int>(queue.capacity());
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};

    std::thread producer([&] {
        int next = 0;
        for (int burst_index = 0; burst_index < bursts; ++burst_index) {
            for (int n = 0; n < burst; ++n) {
                while (!queue.try_push(next)) {
                    if (mismatch.load()) {
                        return;
                    }
                    if (std::chrono::steady_clock::now() >= deadline) {
                        timed_out.store(true);
                        return;
                    }
                    std::this_thread::yield();
                }
                ++next;
            }
            // Leave the queue full for a moment so the consumer sees the
            // empty-to-full edge, then the next burst waits on a full queue.
            std::this_thread::yield();
        }
    });

    std::thread consumer([&] {
        int expected = 0;
        const int total = bursts * burst;
        while (expected < total) {
            int value = -1;
            if (!queue.try_pop(value)) {
                if (std::chrono::steady_clock::now() >= deadline) {
                    timed_out.store(true);
                    return;
                }
                std::this_thread::yield();
                continue;
            }
            if (value != expected) {
                mismatch.store(true);
                return;
            }
            ++expected;
            if ((expected % burst) == 0) {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();
    assert(!timed_out.load());
    assert(!mismatch.load());

    int leftover = -1;
    const bool extra = queue.try_pop(leftover);
    assert(!extra);
    assert(leftover == -1);
}

template<typename Queue>
void test_concurrent_payload(int count) {
    Queue queue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};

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
                mismatch.store(true);
                return;
            }
        }
    });

    producer.join();
    consumer.join();
    assert(!timed_out.load());
    assert(!mismatch.load());

    Correlated leftover;
    leftover.seq = 99;
    const bool extra = queue.try_pop(leftover);
    assert(!extra);
    assert(leftover.seq == 99);
}

template<typename Queue>
void test_concurrent_strings(int count) {
    Queue queue;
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
}
