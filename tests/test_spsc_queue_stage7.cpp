#include "staticflow/spsc_queue_stage7.hpp"
#include "spsc_queue_checks.hpp"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

using DefaultQueue = staticflow::spsc_queue_stage7<int>;
using AcquireQueue = staticflow::spsc_queue_stage7<int,
    staticflow::capacity<64>,
    staticflow::acquire_release,
    staticflow::uncached_index,
    staticflow::unpadded>;
using SeqQueue = staticflow::spsc_queue_stage7<int,
    staticflow::sequential_consistency,
    staticflow::capacity<64>>;
using PaddedQueue = staticflow::spsc_queue_stage7<int,
    staticflow::capacity<64>,
    staticflow::cache_aligned<128>>;
using CachedQueue = staticflow::spsc_queue_stage7<int,
    staticflow::cached_index,
    staticflow::cache_aligned<128>,
    staticflow::capacity<64>,
    staticflow::acquire_release>;
using ReorderedQueue = staticflow::spsc_queue_stage7<int,
    staticflow::acquire_release,
    staticflow::capacity<64>,
    staticflow::cache_aligned<128>,
    staticflow::cached_index>;
using PaddedDefaultQueue = staticflow::spsc_queue_stage7<int,
    staticflow::padded,
    staticflow::capacity<64>>;
using SeqCachedQueue = staticflow::spsc_queue_stage7<int,
    staticflow::capacity<64>,
    staticflow::cached_index,
    staticflow::sequential_consistency,
    staticflow::cache_aligned<128>>;
using CachedUnpaddedQueue = staticflow::spsc_queue_stage7<int,
    staticflow::capacity<64>,
    staticflow::cached_index>;

static_assert(DefaultQueue::storage_size == 64);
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
    staticflow::spsc_queue_stage7<ThrowingConstruct, staticflow::capacity<4>> queue;
    assert(queue.try_emplace(7, false));
    ThrowingConstruct* front = queue.front();
    assert(front != nullptr);
    assert(front->value == 7);
    queue.pop();
    assert(queue.front() == nullptr);
}

void test_move_only() {
    staticflow::spsc_queue_stage7<std::unique_ptr<int>, staticflow::capacity<4>> queue;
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
    staticflow::spsc_queue_stage7<Immobile, staticflow::capacity<4>> queue;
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
    staticflow::spsc_queue_stage7<OverAligned, staticflow::capacity<8>> queue;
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
        staticflow::spsc_queue_stage7<Counted, staticflow::capacity<4>> queue;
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
    staticflow::spsc_queue_stage7<ThrowingConstruct, staticflow::capacity<4>> queue;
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
    staticflow::spsc_queue_stage7<Flaky, staticflow::capacity<4>> queue;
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
    staticflow::spsc_queue_stage7<int, staticflow::capacity<4>> queue;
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
        staticflow::spsc_queue_stage7<Counted, staticflow::capacity<8>> queue;
        assert(queue.try_emplace(1));
        assert(queue.try_emplace(2));
        assert(queue.try_emplace(3));
    }
    assert(Counted::constructed == 3);
    assert(Counted::destroyed == 3);
}

void test_concurrent_unique_ptr() {
    staticflow::spsc_queue_stage7<std::unique_ptr<int>, staticflow::capacity<64>> queue;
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

    test_string_elements<staticflow::spsc_queue_stage7<std::string, staticflow::capacity<3>>>();
    test_concurrent_payload<staticflow::spsc_queue_stage7<Correlated, staticflow::capacity<64>>>(200'000);
    test_concurrent_strings<staticflow::spsc_queue_stage7<std::string,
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

    std::cout << "all spsc_queue_stage7 tests passed\n";
    return 0;
}
