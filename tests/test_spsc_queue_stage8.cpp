#include "staticflow/spsc_queue_stage8.hpp"
#include "spsc_queue_checks.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

using DefaultQueue = staticflow::spsc_queue_stage8<int>;
using AcquireQueue = staticflow::spsc_queue_stage8<int,
    staticflow::capacity<64>,
    staticflow::acquire_release,
    staticflow::uncached_index,
    staticflow::unpadded>;
using SeqQueue = staticflow::spsc_queue_stage8<int,
    staticflow::sequential_consistency,
    staticflow::capacity<64>>;
using PaddedQueue = staticflow::spsc_queue_stage8<int,
    staticflow::capacity<64>,
    staticflow::cache_aligned<128>>;
using CachedQueue = staticflow::spsc_queue_stage8<int,
    staticflow::cached_index,
    staticflow::cache_aligned<128>,
    staticflow::capacity<64>,
    staticflow::acquire_release>;
using ReorderedQueue = staticflow::spsc_queue_stage8<int,
    staticflow::acquire_release,
    staticflow::capacity<64>,
    staticflow::cache_aligned<128>,
    staticflow::cached_index>;
using PaddedDefaultQueue = staticflow::spsc_queue_stage8<int,
    staticflow::padded,
    staticflow::capacity<64>>;
using SeqCachedQueue = staticflow::spsc_queue_stage8<int,
    staticflow::capacity<64>,
    staticflow::cached_index,
    staticflow::sequential_consistency,
    staticflow::cache_aligned<128>>;
using CachedUnpaddedQueue = staticflow::spsc_queue_stage8<int,
    staticflow::capacity<64>,
    staticflow::cached_index>;

static_assert(DefaultQueue::storage_size == 64);
static_assert(DefaultQueue::default_batch_size == 32);
static_assert(!DefaultQueue::uses_cached_index);
static_assert(!DefaultQueue::uses_padded_layout);
static_assert(!DefaultQueue::uses_sequential_consistency);
static_assert(AcquireQueue::storage_size == 64);
static_assert(SeqQueue::uses_sequential_consistency);
static_assert(PaddedQueue::uses_padded_layout);
static_assert(PaddedQueue::cache_alignment == 128);
static_assert(CachedQueue::uses_cached_index);
static_assert(ReorderedQueue::uses_cached_index);
static_assert(sizeof(CachedQueue) == sizeof(ReorderedQueue));
static_assert(!std::is_copy_constructible_v<AcquireQueue>);
static_assert(!std::is_move_constructible_v<AcquireQueue>);
static_assert(!std::is_copy_assignable_v<CachedQueue>);
static_assert(!std::is_move_assignable_v<CachedQueue>);
static_assert(std::is_nothrow_destructible_v<AcquireQueue>);

struct Counted {
    static int constructed;
    static int destroyed;
    int value = 0;

    Counted() { ++constructed; }
    explicit Counted(int v) : value(v) { ++constructed; }
    Counted(const Counted& other) : value(other.value) { ++constructed; }
    Counted(Counted&& other) noexcept : value(other.value) {
        other.value = -1;
        ++constructed;
    }
    Counted& operator=(const Counted&) = default;
    Counted& operator=(Counted&&) = default;
    ~Counted() { ++destroyed; }
};

int Counted::constructed = 0;
int Counted::destroyed = 0;

struct ThrowingConstruct {
    int value = 0;
    explicit ThrowingConstruct(int v, bool throw_now) : value(v) {
        if (throw_now) {
            throw std::runtime_error("construct");
        }
    }
    ThrowingConstruct(const ThrowingConstruct&) = default;
    ThrowingConstruct& operator=(const ThrowingConstruct&) = default;
};

struct Immobile {
    int value = 0;
    explicit Immobile(int v) : value(v) {}
    Immobile(const Immobile&) = delete;
    Immobile(Immobile&&) = delete;
    Immobile& operator=(const Immobile&) = delete;
    Immobile& operator=(Immobile&&) = delete;
};

struct alignas(64) OverAligned {
    int value = 0;
    explicit OverAligned(int v) : value(v) {}
};

void reset_counted() {
    Counted::constructed = 0;
    Counted::destroyed = 0;
}

void test_non_default_constructible() {
    staticflow::spsc_queue_stage8<ThrowingConstruct, staticflow::capacity<4>> queue;
    assert(queue.try_emplace(7, false));
    ThrowingConstruct* front = queue.front();
    assert(front != nullptr);
    assert(front->value == 7);
    queue.pop();
    assert(queue.front() == nullptr);
}

void test_move_only() {
    staticflow::spsc_queue_stage8<std::unique_ptr<int>, staticflow::capacity<4>> queue;
    assert(queue.try_push(std::make_unique<int>(11)));
    std::unique_ptr<int> out;
    assert(queue.try_pop(out));
    assert(out != nullptr);
    assert(*out == 11);

    auto owned = std::make_unique<int>(12);
    assert(queue.try_push(std::move(owned)));
    assert(owned == nullptr);
    std::unique_ptr<int>* live = queue.front();
    assert(live != nullptr);
    assert(**live == 12);
    queue.pop();
}

void test_immobile_emplace_and_front() {
    staticflow::spsc_queue_stage8<Immobile, staticflow::capacity<4>> queue;
    assert(queue.try_emplace(3));
    assert(queue.try_emplace(4));
    Immobile* first = queue.front();
    assert(first != nullptr);
    assert(first->value == 3);
    queue.pop();
    Immobile* second = queue.front();
    assert(second != nullptr);
    assert(second->value == 4);
    queue.pop();
    assert(queue.front() == nullptr);
}

void test_over_aligned() {
    staticflow::spsc_queue_stage8<OverAligned, staticflow::capacity<8>> queue;
    for (int i = 0; i < 7; ++i) {
        assert(queue.try_emplace(i));
    }
    assert(!queue.try_emplace(7));
    for (int i = 0; i < 7; ++i) {
        OverAligned* element = queue.front();
        assert(element != nullptr);
        assert(reinterpret_cast<std::uintptr_t>(element) % 64 == 0);
        assert(element->value == i);
        queue.pop();
    }
}

void test_lifetime_counts_and_full_queue() {
    reset_counted();
    {
        staticflow::spsc_queue_stage8<Counted, staticflow::capacity<4>> queue;
        assert(queue.try_emplace(1));
        assert(queue.try_emplace(2));
        assert(queue.try_emplace(3));
        assert(!queue.try_emplace(4));
        assert(Counted::constructed == 3);
        Counted out;
        assert(queue.try_pop(out));
        assert(out.value == 1);
        queue.pop();
        assert(Counted::destroyed >= 2);
    }
    assert(Counted::constructed == Counted::destroyed);
}

void test_throwing_constructor_does_not_publish() {
    staticflow::spsc_queue_stage8<ThrowingConstruct, staticflow::capacity<4>> queue;
    bool threw = false;
    try {
        queue.try_emplace(1, true);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
    assert(queue.front() == nullptr);
    assert(queue.try_emplace(2, false));
    assert(queue.front()->value == 2);
    queue.pop();
}

void test_throwing_assignment_preserves_element() {
    staticflow::spsc_queue_stage8<Flaky, staticflow::capacity<4>> queue;
    assert(queue.try_push(Flaky{1, false}));
    Flaky output;
    output.poison = true;
    bool threw = false;
    try {
        queue.try_pop(output);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
    Flaky* live = queue.front();
    assert(live != nullptr);
    assert(live->n == 1);
    Flaky recovered;
    assert(queue.try_pop(recovered));
    assert(recovered.n == 1);
}

void test_front_pop_wraparound() {
    staticflow::spsc_queue_stage8<int, staticflow::capacity<4>> queue;
    int next_in = 0;
    int next_out = 0;
    for (int lap = 0; lap < 40; ++lap) {
        while (queue.try_emplace(next_in)) {
            ++next_in;
        }
        assert(!queue.try_emplace(-1));
        while (int* element = queue.front()) {
            assert(*element == next_out);
            queue.pop();
            ++next_out;
        }
    }
    assert(next_in == next_out);
}

void test_remaining_elements_destroyed() {
    reset_counted();
    {
        staticflow::spsc_queue_stage8<Counted, staticflow::capacity<8>> queue;
        assert(queue.try_emplace(1));
        assert(queue.try_emplace(2));
        assert(queue.try_emplace(3));
    }
    assert(Counted::constructed == 3);
    assert(Counted::destroyed == 3);
}

void test_concurrent_unique_ptr() {
    staticflow::spsc_queue_stage8<std::unique_ptr<int>, staticflow::capacity<64>> queue;
    constexpr int count = 100'000;
    std::thread producer([&] {
        for (int i = 0; i < count; ++i) {
            auto item = std::make_unique<int>(i);
            while (!queue.try_push(std::move(item))) {
                std::this_thread::yield();
            }
        }
    });
    std::thread consumer([&] {
        for (int i = 0; i < count; ++i) {
            std::unique_ptr<int>* live = nullptr;
            while ((live = queue.front()) == nullptr) {
                std::this_thread::yield();
            }
            assert(*live != nullptr);
            assert(**live == i);
            queue.pop();
        }
    });
    producer.join();
    consumer.join();
    assert(queue.front() == nullptr);
}

template<typename Queue>
void test_policy_int_queue() {
    test_initial_empty_rejection<Queue>();
    test_capacity_full_fifo_and_wrap<Queue>();
    test_concurrent_ints<Queue>(200'000);
}

struct BatchCounted {
    static int constructed;
    static int destroyed;
    int value = 0;

    BatchCounted() { ++constructed; }
    explicit BatchCounted(int v) : value(v) { ++constructed; }
    BatchCounted(const BatchCounted& other) : value(other.value) { ++constructed; }
    BatchCounted(BatchCounted&& other) noexcept : value(other.value) {
        other.value = -1;
        ++constructed;
    }
    BatchCounted& operator=(const BatchCounted&) = default;
    BatchCounted& operator=(BatchCounted&&) = default;
    ~BatchCounted() { ++destroyed; }
};

int BatchCounted::constructed = 0;
int BatchCounted::destroyed = 0;

struct ThrowOnValue {
    static int throw_on;
    static int constructed;
    static int destroyed;
    int value = 0;

    explicit ThrowOnValue(int v) : value(v) {
        if (v == throw_on) {
            throw std::runtime_error("batch construct");
        }
        ++constructed;
    }
    ThrowOnValue(const ThrowOnValue& other) : value(other.value) {
        if (value == throw_on) {
            throw std::runtime_error("batch construct");
        }
        ++constructed;
    }
    ThrowOnValue& operator=(const ThrowOnValue&) = default;
    ~ThrowOnValue() { ++destroyed; }
};

int ThrowOnValue::throw_on = -1;
int ThrowOnValue::constructed = 0;
int ThrowOnValue::destroyed = 0;

void reset_batch_counted() {
    BatchCounted::constructed = 0;
    BatchCounted::destroyed = 0;
}

void reset_throw_on_value() {
    ThrowOnValue::throw_on = -1;
    ThrowOnValue::constructed = 0;
    ThrowOnValue::destroyed = 0;
}

template<typename Queue>
void drain_ints(Queue& queue, int& next_out, std::size_t expected) {
    std::size_t seen = 0;
    while (int* element = queue.front()) {
        assert(*element == next_out);
        queue.pop();
        ++next_out;
        ++seen;
    }
    assert(seen == expected);
}

template<typename Queue>
void test_batch_empty_and_full() {
    Queue queue;
    std::array<int, 4> values{1, 2, 3, 4};

    const std::size_t consumed_empty = queue.consume_batch(8, [](int&) {});
    assert(consumed_empty == 0);

    const std::size_t pushed = queue.try_push_batch(values.begin(), values.end(), 8);
    assert(pushed == 4);

    while (queue.try_push(-1)) {
    }
    const std::size_t pushed_full = queue.try_push_batch(values.begin(), values.end(), 8);
    assert(pushed_full == 0);

    int* first = queue.front();
    assert(first != nullptr);
    assert(*first == 1);
    queue.pop();

    int next_out = 2;
    const std::size_t consumed = queue.consume_batch(64, [&](int& value) {
        if (next_out <= 4) {
            assert(value == next_out);
        } else {
            assert(value == -1);
        }
        ++next_out;
    });
    assert(consumed + 1 == queue.capacity());
}

template<typename Queue>
void test_batch_sizes_and_partial(std::size_t batch_size) {
    Queue queue;
    const std::size_t cap = queue.capacity();
    std::vector<int> values(cap + batch_size + 3);
    for (std::size_t i = 0; i < values.size(); ++i) {
        values[i] = static_cast<int>(i);
    }

    const std::size_t first = queue.try_push_batch(
        values.begin(), values.end(), batch_size);
    const std::size_t expected_first = batch_size < cap ? batch_size : cap;
    assert(first == expected_first);

    int next_out = 0;
    const std::size_t consumed = queue.consume_batch(batch_size, [&](int& value) {
        assert(value == next_out);
        ++next_out;
    });
    assert(consumed == expected_first);

    const std::size_t remaining_request = cap + 5;
    const std::size_t second = queue.try_push_batch(
        values.begin() + static_cast<std::ptrdiff_t>(first),
        values.end(),
        remaining_request);
    assert(second == cap);
    assert(!queue.try_push(-1));

    const std::size_t drained = queue.consume_batch(remaining_request, [&](int& value) {
        assert(value == next_out);
        ++next_out;
    });
    assert(drained == cap);
    assert(queue.front() == nullptr);
}

template<typename Queue>
void test_default_batch_limit() {
    Queue queue;
    std::vector<int> values(queue.default_batch_size + 8);
    for (std::size_t i = 0; i < values.size(); ++i) {
        values[i] = static_cast<int>(i);
    }
    const std::size_t pushed = queue.try_push_batch(values.begin(), values.end());
    const std::size_t expected = queue.default_batch_size < queue.capacity()
        ? queue.default_batch_size
        : queue.capacity();
    assert(pushed == expected);

    int next_out = 0;
    const std::size_t consumed = queue.consume_batch([&](int& value) {
        assert(value == next_out);
        ++next_out;
    });
    assert(consumed == expected);
}

template<typename Queue>
void test_batch_wraparound() {
    Queue queue;
    const std::size_t cap = queue.capacity();
    assert(cap >= 4);

    for (std::size_t i = 0; i < cap; ++i) {
        assert(queue.try_push(static_cast<int>(i)));
    }
    int next_out = 0;
    for (std::size_t i = 0; i < cap - 2; ++i) {
        int value = -1;
        assert(queue.try_pop(value));
        assert(value == next_out);
        ++next_out;
    }

    std::vector<int> wrap(cap);
    for (std::size_t i = 0; i < wrap.size(); ++i) {
        wrap[i] = static_cast<int>(100 + i);
    }
    const std::size_t pushed = queue.try_push_batch(wrap.begin(), wrap.end(), cap);
    assert(pushed == cap - 2);

    const std::size_t consumed = queue.consume_batch(cap, [&](int& value) {
        if (next_out < static_cast<int>(cap)) {
            assert(value == next_out);
        } else {
            assert(value == 100 + (next_out - static_cast<int>(cap)));
        }
        ++next_out;
    });
    assert(consumed == cap);
    assert(queue.front() == nullptr);
}

void test_batch_move_only_and_strings() {
    staticflow::spsc_queue_stage8<std::unique_ptr<int>, staticflow::capacity<8>> queue;
    std::vector<std::unique_ptr<int>> items;
    items.push_back(std::make_unique<int>(1));
    items.push_back(std::make_unique<int>(2));
    items.push_back(std::make_unique<int>(3));

    const std::size_t pushed = queue.try_push_batch(
        std::make_move_iterator(items.begin()),
        std::make_move_iterator(items.end()),
        8);
    assert(pushed == 3);
    assert(items[0] == nullptr);

    int expected = 1;
    const std::size_t consumed = queue.consume_batch(8, [&](std::unique_ptr<int>& value) {
        assert(value != nullptr);
        assert(*value == expected);
        ++expected;
    });
    assert(consumed == 3);

    staticflow::spsc_queue_stage8<std::string, staticflow::capacity<8>> strings;
    std::array<std::string, 3> words{
        std::string(32, 'a'),
        std::string(32, 'b'),
        std::string(32, 'c')};
    assert(strings.try_push_batch(words.begin(), words.end(), 8) == 3);
    std::size_t index = 0;
    assert(strings.consume_batch(8, [&](std::string& value) {
        assert(value == words[index]);
        ++index;
    }) == 3);
}

void test_batch_lifetime_counts() {
    reset_batch_counted();
    {
        staticflow::spsc_queue_stage8<BatchCounted, staticflow::capacity<8>> queue;
        std::array<BatchCounted, 4> values{
            BatchCounted{1}, BatchCounted{2}, BatchCounted{3}, BatchCounted{4}};
        const int after_source = BatchCounted::constructed;
        assert(queue.try_push_batch(values.begin(), values.end(), 8) == 4);
        assert(BatchCounted::constructed == after_source + 4);

        int expected = 1;
        assert(queue.consume_batch(8, [&](BatchCounted& value) {
            assert(value.value == expected);
            ++expected;
        }) == 4);
        assert(BatchCounted::destroyed >= 4);
    }
    assert(BatchCounted::constructed == BatchCounted::destroyed);
}

void test_batch_throwing_constructor_publishes_prefix() {
    reset_throw_on_value();
    staticflow::spsc_queue_stage8<ThrowOnValue, staticflow::capacity<8>> queue;
    std::array<int, 4> values{1, 2, 3, 4};
    ThrowOnValue::throw_on = 3;

    bool threw = false;
    try {
        queue.try_push_batch(values.begin(), values.end(), 8);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
    assert(ThrowOnValue::constructed == 2);

    ThrowOnValue* first = queue.front();
    assert(first != nullptr);
    assert(first->value == 1);
    queue.pop();
    ThrowOnValue* second = queue.front();
    assert(second != nullptr);
    assert(second->value == 2);
    queue.pop();
    assert(queue.front() == nullptr);

    ThrowOnValue::throw_on = 1;
    threw = false;
    try {
        queue.try_push_batch(values.begin(), values.end(), 8);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
    assert(queue.front() == nullptr);
}

void test_batch_throwing_callback_publishes_prefix() {
    staticflow::spsc_queue_stage8<int, staticflow::capacity<8>> queue;
    std::array<int, 4> values{1, 2, 3, 4};
    assert(queue.try_push_batch(values.begin(), values.end(), 8) == 4);

    bool threw = false;
    try {
        queue.consume_batch(8, [](int& value) {
            if (value == 3) {
                value = 99;
                throw std::runtime_error("callback");
            }
        });
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);

    int* live = queue.front();
    assert(live != nullptr);
    assert(*live == 99);
    queue.pop();
    live = queue.front();
    assert(live != nullptr);
    assert(*live == 4);
    queue.pop();
    assert(queue.front() == nullptr);

    assert(queue.try_push_batch(values.begin(), values.end(), 8) == 4);
    threw = false;
    try {
        queue.consume_batch(8, [](int&) {
            throw std::runtime_error("first");
        });
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
    live = queue.front();
    assert(live != nullptr);
    assert(*live == 1);
}

template<typename Queue>
void test_mixed_single_and_batch() {
    Queue queue;
    assert(queue.try_push(1));
    std::array<int, 3> rest{2, 3, 4};
    assert(queue.try_push_batch(rest.begin(), rest.end(), 8) == 3);
    assert(queue.try_push(5) || queue.capacity() < 5);

    int value = -1;
    assert(queue.try_pop(value));
    assert(value == 1);

    int expected = 2;
    const std::size_t consumed = queue.consume_batch(2, [&](int& element) {
        assert(element == expected);
        ++expected;
    });
    assert(consumed == 2);
    assert(queue.try_pop(value));
    assert(value == 4);
    if (queue.capacity() >= 5) {
        assert(queue.try_pop(value));
        assert(value == 5);
    }
    assert(queue.front() == nullptr);
}

template<typename Queue>
void test_concurrent_batch_fifo(int count, std::size_t batch_size) {
    Queue queue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};

    std::thread producer([&] {
        int next = 0;
        std::vector<int> chunk(batch_size);
        while (next < count) {
            const std::size_t n = static_cast<std::size_t>(
                std::min(static_cast<int>(batch_size), count - next));
            for (std::size_t i = 0; i < n; ++i) {
                chunk[i] = next + static_cast<int>(i);
            }
            std::size_t pushed = 0;
            while (pushed < n) {
                pushed += queue.try_push_batch(
                    chunk.begin() + static_cast<std::ptrdiff_t>(pushed),
                    chunk.begin() + static_cast<std::ptrdiff_t>(n),
                    n - pushed);
                if (pushed < n) {
                    if (std::chrono::steady_clock::now() >= deadline) {
                        timed_out.store(true);
                        return;
                    }
                    std::this_thread::yield();
                }
            }
            next += static_cast<int>(n);
        }
    });

    std::thread consumer([&] {
        int expected = 0;
        while (expected < count) {
            const std::size_t consumed = queue.consume_batch(
                batch_size, [&](int& value) {
                    if (value != expected) {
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
    assert(queue.front() == nullptr);
}

template<typename Queue>
void test_concurrent_mixed_ops(int count) {
    Queue queue;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    std::atomic<bool> timed_out{false};
    std::atomic<bool> mismatch{false};

    std::thread producer([&] {
        int next = 0;
        while (next < count) {
            if ((next % 3) == 0) {
                while (!queue.try_push(next)) {
                    if (std::chrono::steady_clock::now() >= deadline) {
                        timed_out.store(true);
                        return;
                    }
                    std::this_thread::yield();
                }
                ++next;
            } else {
                std::array<int, 2> pair{next, next + 1};
                const std::size_t want = (next + 1 < count) ? 2u : 1u;
                std::size_t pushed = 0;
                while (pushed < want) {
                    pushed += queue.try_push_batch(
                        pair.begin() + static_cast<std::ptrdiff_t>(pushed),
                        pair.begin() + static_cast<std::ptrdiff_t>(want),
                        want - pushed);
                    if (pushed < want) {
                        if (std::chrono::steady_clock::now() >= deadline) {
                            timed_out.store(true);
                            return;
                        }
                        std::this_thread::yield();
                    }
                }
                next += static_cast<int>(want);
            }
        }
    });

    std::thread consumer([&] {
        int expected = 0;
        while (expected < count) {
            if ((expected % 2) == 0) {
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
            } else {
                const std::size_t consumed = queue.consume_batch(3, [&](int& value) {
                    if (value != expected) {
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
        }
    });

    producer.join();
    consumer.join();
    assert(!timed_out.load());
    assert(!mismatch.load());
    assert(queue.front() == nullptr);
}

template<typename Queue>
void test_batch_suite() {
    test_batch_empty_and_full<Queue>();
    for (std::size_t batch_size : {1u, 2u, 4u, 8u, 16u, 32u, 64u}) {
        test_batch_sizes_and_partial<Queue>(batch_size);
    }
    test_default_batch_limit<Queue>();
    test_batch_wraparound<Queue>();
    test_mixed_single_and_batch<Queue>();
}

int main() {
    std::cout << "sizeof default=" << sizeof(DefaultQueue)
              << " padded=" << sizeof(PaddedQueue)
              << " cached=" << sizeof(CachedQueue)
              << " slot_stride=" << DefaultQueue::layout().slot_stride
              << "\n";

    test_non_default_constructible();
    test_move_only();
    test_immobile_emplace_and_front();
    test_over_aligned();
    test_lifetime_counts_and_full_queue();
    test_throwing_constructor_does_not_publish();
    test_throwing_assignment_preserves_element();
    test_front_pop_wraparound();
    test_remaining_elements_destroyed();
    test_concurrent_unique_ptr();

    test_string_elements<staticflow::spsc_queue_stage8<std::string, staticflow::capacity<3>>>();
    test_concurrent_payload<staticflow::spsc_queue_stage8<Correlated, staticflow::capacity<64>>>(200'000);
    test_concurrent_strings<staticflow::spsc_queue_stage8<std::string,
        staticflow::capacity<8>,
        staticflow::cached_index,
        staticflow::cache_aligned<128>>>(50'000);

    test_policy_int_queue<DefaultQueue>();
    test_policy_int_queue<AcquireQueue>();
    test_policy_int_queue<SeqQueue>();
    test_policy_int_queue<PaddedQueue>();
    test_policy_int_queue<CachedQueue>();
    test_policy_int_queue<ReorderedQueue>();
    test_policy_int_queue<PaddedDefaultQueue>();
    test_policy_int_queue<SeqCachedQueue>();
    test_policy_int_queue<CachedUnpaddedQueue>();
    test_uneven_speeds<CachedQueue>(100'000);
    test_bursty_full_and_empty<CachedQueue>(1'000);

    using BatchDefault = staticflow::spsc_queue_stage8<int, staticflow::capacity<64>>;
    using BatchSmall = staticflow::spsc_queue_stage8<int,
        staticflow::capacity<40>,
        staticflow::batch<8>>;
    using BatchCached = staticflow::spsc_queue_stage8<int,
        staticflow::capacity<64>,
        staticflow::cached_index,
        staticflow::cache_aligned<128>,
        staticflow::batch<16>>;
    using BatchSeq = staticflow::spsc_queue_stage8<int,
        staticflow::capacity<64>,
        staticflow::sequential_consistency,
        staticflow::batch<4>>;
    using BatchUncached = staticflow::spsc_queue_stage8<int,
        staticflow::capacity<64>,
        staticflow::uncached_index,
        staticflow::unpadded,
        staticflow::acquire_release,
        staticflow::batch<32>>;

    static_assert(BatchSmall::default_batch_size == 8);
    static_assert(BatchCached::default_batch_size == 16);
    static_assert(BatchSeq::default_batch_size == 4);

    test_batch_suite<BatchDefault>();
    test_batch_suite<BatchSmall>();
    test_batch_suite<BatchCached>();
    test_batch_suite<BatchSeq>();
    test_batch_suite<BatchUncached>();
    test_batch_move_only_and_strings();
    test_batch_lifetime_counts();
    test_batch_throwing_constructor_publishes_prefix();
    test_batch_throwing_callback_publishes_prefix();
    test_concurrent_batch_fifo<BatchDefault>(200'000, 8);
    test_concurrent_batch_fifo<BatchCached>(200'000, 16);
    test_concurrent_batch_fifo<BatchSeq>(100'000, 4);
    test_concurrent_mixed_ops<BatchCached>(100'000);
    test_concurrent_mixed_ops<BatchUncached>(100'000);

    std::cout << "all spsc_queue_stage8 tests passed\n";
    return 0;
}
