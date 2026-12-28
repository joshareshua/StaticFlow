#include "staticflow/spsc_queue_stage6.hpp"
#include "staticflow/spsc_queue_acq_rel.hpp"
#include "staticflow/spsc_queue_cached.hpp"
#include "staticflow/spsc_queue_padded.hpp"
#include "staticflow/spsc_queue_seq_cst.hpp"
#include "spsc_queue_checks.hpp"

#include <cassert>
#include <cstddef>
#include <iostream>
#include <type_traits>

using DefaultQueue = staticflow::spsc_queue_stage6<int>;
using AcquireQueue = staticflow::spsc_queue_stage6<int,
    staticflow::capacity<64>,
    staticflow::acquire_release,
    staticflow::uncached_index,
    staticflow::unpadded>;
using SeqQueue = staticflow::spsc_queue_stage6<int,
    staticflow::sequential_consistency,
    staticflow::capacity<64>>;
using PaddedQueue = staticflow::spsc_queue_stage6<int,
    staticflow::capacity<64>,
    staticflow::cache_aligned<128>>;
using CachedQueue = staticflow::spsc_queue_stage6<int,
    staticflow::cached_index,
    staticflow::cache_aligned<128>,
    staticflow::capacity<64>,
    staticflow::acquire_release>;
using ReorderedQueue = staticflow::spsc_queue_stage6<int,
    staticflow::acquire_release,
    staticflow::capacity<64>,
    staticflow::cache_aligned<128>,
    staticflow::cached_index>;
using PaddedDefaultQueue = staticflow::spsc_queue_stage6<int,
    staticflow::padded,
    staticflow::capacity<64>>;
using SeqCachedQueue = staticflow::spsc_queue_stage6<int,
    staticflow::capacity<64>,
    staticflow::cached_index,
    staticflow::sequential_consistency,
    staticflow::cache_aligned<128>>;
using CachedUnpaddedQueue = staticflow::spsc_queue_stage6<int,
    staticflow::capacity<64>,
    staticflow::cached_index>;

static_assert(DefaultQueue::storage_size == 64);
static_assert(!DefaultQueue::uses_cached_index);
static_assert(!DefaultQueue::uses_padded_layout);
static_assert(!DefaultQueue::uses_sequential_consistency);
static_assert(DefaultQueue::cache_alignment == 0);

static_assert(AcquireQueue::storage_size == 64);
static_assert(SeqQueue::uses_sequential_consistency);
static_assert(PaddedQueue::uses_padded_layout);
static_assert(PaddedQueue::cache_alignment == 128);
static_assert(CachedQueue::uses_cached_index);
static_assert(CachedQueue::uses_padded_layout);
static_assert(ReorderedQueue::uses_cached_index);
static_assert(ReorderedQueue::cache_alignment == 128);
static_assert(PaddedDefaultQueue::uses_padded_layout);
static_assert(PaddedDefaultQueue::cache_alignment == staticflow::default_cache_alignment);
static_assert(SeqCachedQueue::uses_cached_index);
static_assert(SeqCachedQueue::uses_sequential_consistency);
static_assert(CachedUnpaddedQueue::uses_cached_index);
static_assert(!CachedUnpaddedQueue::uses_padded_layout);
static_assert(sizeof(CachedUnpaddedQueue) < sizeof(CachedQueue));

static_assert(sizeof(AcquireQueue) == sizeof(staticflow::spsc_queue_acq_rel<int, 64>));
static_assert(sizeof(SeqQueue) == sizeof(staticflow::spsc_queue_seq_cst<int, 64>));
static_assert(sizeof(PaddedQueue) == sizeof(staticflow::spsc_queue_padded<int, 64, 128>));
static_assert(alignof(PaddedQueue) == alignof(staticflow::spsc_queue_padded<int, 64, 128>));
static_assert(sizeof(CachedQueue) == sizeof(staticflow::spsc_queue_cached<int, 64, 128>));
static_assert(alignof(CachedQueue) == alignof(staticflow::spsc_queue_cached<int, 64, 128>));
static_assert(sizeof(CachedQueue) == sizeof(ReorderedQueue));
static_assert(PaddedQueue::layout().buffer_offset
    == staticflow::spsc_queue_padded<int, 64, 128>::layout().buffer_offset);
static_assert(PaddedQueue::layout().head_offset
    == staticflow::spsc_queue_padded<int, 64, 128>::layout().head_offset);
static_assert(PaddedQueue::layout().tail_offset
    == staticflow::spsc_queue_padded<int, 64, 128>::layout().tail_offset);
static_assert(CachedQueue::layout().buffer_offset
    == staticflow::spsc_queue_cached<int, 64, 128>::layout().buffer_offset);
static_assert(CachedQueue::layout().head_offset
    == staticflow::spsc_queue_cached<int, 64, 128>::layout().head_offset);
static_assert(CachedQueue::layout().cached_tail_offset
    == staticflow::spsc_queue_cached<int, 64, 128>::layout().cached_tail_offset);
static_assert(CachedQueue::layout().tail_offset
    == staticflow::spsc_queue_cached<int, 64, 128>::layout().tail_offset);
static_assert(CachedQueue::layout().cached_head_offset
    == staticflow::spsc_queue_cached<int, 64, 128>::layout().cached_head_offset);

static_assert(!std::is_copy_constructible_v<AcquireQueue>);
static_assert(!std::is_move_constructible_v<AcquireQueue>);
static_assert(!std::is_copy_assignable_v<CachedQueue>);
static_assert(!std::is_move_assignable_v<CachedQueue>);

void test_policy_queue(const char* name) {
    std::cout << "testing " << name << "\n";
}

int main() {
    std::cout << "sizeof acq_rel=" << sizeof(staticflow::spsc_queue_acq_rel<int, 64>)
              << " policy_acq=" << sizeof(AcquireQueue)
              << " seq_cst=" << sizeof(staticflow::spsc_queue_seq_cst<int, 64>)
              << " policy_seq=" << sizeof(SeqQueue)
              << " padded=" << sizeof(staticflow::spsc_queue_padded<int, 64, 128>)
              << " policy_padded=" << sizeof(PaddedQueue)
              << " cached=" << sizeof(staticflow::spsc_queue_cached<int, 64, 128>)
              << " policy_cached=" << sizeof(CachedQueue)
              << " default=" << sizeof(DefaultQueue)
              << "\n";

    test_policy_queue("acquire_release");
    test_initial_empty_rejection<AcquireQueue>();
    test_capacity_full_fifo_and_wrap<AcquireQueue>();
    test_string_elements<staticflow::spsc_queue_stage6<std::string, staticflow::capacity<3>>>();
    test_assignment_exception_preserves_indices<
        staticflow::spsc_queue_stage6<Flaky, staticflow::capacity<4>>>();
    test_concurrent_ints<AcquireQueue>(1'000'000);
    test_concurrent_payload<staticflow::spsc_queue_stage6<Correlated, staticflow::capacity<64>>>(1'000'000);

    test_policy_queue("sequential_consistency");
    test_capacity_full_fifo_and_wrap<SeqQueue>();
    test_concurrent_ints<SeqQueue>(1'000'000);

    test_policy_queue("padded");
    test_capacity_full_fifo_and_wrap<PaddedQueue>();
    test_concurrent_ints<PaddedQueue>(1'000'000);
    test_uneven_speeds<PaddedQueue>(200'000);
    test_bursty_full_and_empty<PaddedQueue>(2'000);

    test_policy_queue("cached reordered");
    test_capacity_full_fifo_and_wrap<ReorderedQueue>();
    test_concurrent_ints<CachedQueue>(1'000'000);
    test_uneven_speeds<CachedQueue>(200'000);
    test_bursty_full_and_empty<CachedQueue>(2'000);
    test_concurrent_strings<staticflow::spsc_queue_stage6<std::string,
        staticflow::capacity<8>,
        staticflow::cached_index,
        staticflow::cache_aligned<128>>>(100'000);

    test_policy_queue("padded default alignment");
    test_capacity_full_fifo_and_wrap<PaddedDefaultQueue>();
    test_concurrent_ints<PaddedDefaultQueue>(200'000);

    test_policy_queue("seq_cst cached");
    test_capacity_full_fifo_and_wrap<SeqCachedQueue>();
    test_concurrent_ints<SeqCachedQueue>(200'000);

    test_policy_queue("cached unpadded");
    test_capacity_full_fifo_and_wrap<CachedUnpaddedQueue>();
    test_concurrent_ints<CachedUnpaddedQueue>(200'000);

    test_policy_queue("default");
    test_capacity_full_fifo_and_wrap<DefaultQueue>();
    assert(DefaultQueue{}.capacity() == 63);

    constexpr auto padded_layout = PaddedQueue::layout();
    constexpr auto cached_layout = CachedQueue::layout();
    std::cout << "policy padded layout buffer=" << padded_layout.buffer_offset
              << " head=" << padded_layout.head_offset
              << " tail=" << padded_layout.tail_offset
              << " alignof=" << alignof(PaddedQueue)
              << "\n";
    std::cout << "policy cached layout buffer=" << cached_layout.buffer_offset
              << " head=" << cached_layout.head_offset
              << " cached_tail=" << cached_layout.cached_tail_offset
              << " tail=" << cached_layout.tail_offset
              << " cached_head=" << cached_layout.cached_head_offset
              << " alignof=" << alignof(CachedQueue)
              << "\n";

    std::cout << "all spsc_queue_stage6 tests passed\n";
    return 0;
}
