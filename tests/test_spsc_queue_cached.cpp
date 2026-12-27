#include "staticflow/spsc_queue_cached.hpp"
#include "spsc_queue_checks.hpp"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <type_traits>

static_assert(!std::is_copy_constructible_v<staticflow::spsc_queue_cached<int, 4>>);
static_assert(!std::is_copy_assignable_v<staticflow::spsc_queue_cached<int, 4>>);
static_assert(!std::is_move_constructible_v<staticflow::spsc_queue_cached<int, 4>>);
static_assert(!std::is_move_assignable_v<staticflow::spsc_queue_cached<int, 4>>);
static_assert(std::is_standard_layout_v<staticflow::spsc_queue_cached<int, 64>>);

void test_cached_layout() {
    using Queue = staticflow::spsc_queue_cached<int, 64>;
    constexpr std::size_t align = staticflow::default_cache_alignment;

    constexpr auto offsets = Queue::layout();
    static_assert(alignof(Queue) >= align);
    static_assert(offsets.consumer_offset % align == 0);
    static_assert(offsets.producer_offset % align == 0);
    static_assert(offsets.producer_offset >= offsets.consumer_offset + align);
    static_assert(offsets.head_offset / align == offsets.cached_tail_offset / align);
    static_assert(offsets.tail_offset / align == offsets.cached_head_offset / align);
    static_assert(offsets.head_offset / align != offsets.tail_offset / align);
    static_assert(sizeof(Queue::consumer_state) % align == 0);
    static_assert(sizeof(Queue::producer_state) % align == 0);

    Queue queue;
    const auto base = reinterpret_cast<std::uintptr_t>(&queue);
    const auto head = base + offsets.head_offset;
    const auto cached_tail = base + offsets.cached_tail_offset;
    const auto tail = base + offsets.tail_offset;
    const auto cached_head = base + offsets.cached_head_offset;
    assert(head / align == cached_tail / align);
    assert(tail / align == cached_head / align);
    assert(head / align != tail / align);

    std::cout << "cached layout alignof=" << alignof(Queue)
              << " sizeof=" << sizeof(Queue)
              << " buffer=" << offsets.buffer_offset
              << " head=" << offsets.head_offset
              << " cached_tail=" << offsets.cached_tail_offset
              << " tail=" << offsets.tail_offset
              << " cached_head=" << offsets.cached_head_offset
              << " head_addr=" << head
              << " tail_addr=" << tail
              << " consumer_state_size=" << sizeof(Queue::consumer_state)
              << " producer_state_size=" << sizeof(Queue::producer_state)
              << " default_align=" << align
              << " library_interference=" << staticflow::library_destructive_interference_size
              << "\n";
}

int main() {
    test_cached_layout();

    test_initial_empty_rejection<staticflow::spsc_queue_cached<int, 4>>();
    test_capacity_full_fifo_and_wrap<staticflow::spsc_queue_cached<int, 2>>();
    test_capacity_full_fifo_and_wrap<staticflow::spsc_queue_cached<int, 3>>();
    test_capacity_full_fifo_and_wrap<staticflow::spsc_queue_cached<int, 5>>();
    test_capacity_full_fifo_and_wrap<staticflow::spsc_queue_cached<int, 64>>();
    test_capacity_full_fifo_and_wrap<staticflow::spsc_queue_cached<int, 1024>>();
    test_string_elements<staticflow::spsc_queue_cached<std::string, 3>>();
    test_assignment_exception_preserves_indices<staticflow::spsc_queue_cached<Flaky, 4>>();

    test_concurrent_ints<staticflow::spsc_queue_cached<int, 2>>(1'000'000);
    test_concurrent_ints<staticflow::spsc_queue_cached<int, 3>>(1'000'000);
    test_concurrent_ints<staticflow::spsc_queue_cached<int, 5>>(1'000'000);
    test_concurrent_ints<staticflow::spsc_queue_cached<int, 64>>(1'000'000);
    test_concurrent_ints<staticflow::spsc_queue_cached<int, 1024>>(1'000'000);
    test_uneven_speeds<staticflow::spsc_queue_cached<int, 64>>(1'000'000);
    test_bursty_full_and_empty<staticflow::spsc_queue_cached<int, 2>>(10'000);
    test_bursty_full_and_empty<staticflow::spsc_queue_cached<int, 64>>(10'000);
    test_concurrent_payload<staticflow::spsc_queue_cached<Correlated, 64>>(1'000'000);
    test_concurrent_strings<staticflow::spsc_queue_cached<std::string, 8>>(100'000);

    std::cout << "all spsc_queue_cached tests passed\n";
    return 0;
}
