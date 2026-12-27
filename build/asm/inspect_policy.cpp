#include "staticflow/spsc_queue.hpp"
#include "staticflow/spsc_queue_acq_rel.hpp"
#include "staticflow/spsc_queue_cached.hpp"
#include "staticflow/spsc_queue_padded.hpp"
#include "staticflow/spsc_queue_seq_cst.hpp"

using PolicyAcq = staticflow::spsc_queue<int,
    staticflow::capacity<64>,
    staticflow::acquire_release,
    staticflow::uncached_index,
    staticflow::unpadded>;
using PolicySeq = staticflow::spsc_queue<int,
    staticflow::capacity<64>,
    staticflow::sequential_consistency>;
using PolicyPadded = staticflow::spsc_queue<int,
    staticflow::capacity<64>,
    staticflow::cache_aligned<128>>;
using PolicyCached = staticflow::spsc_queue<int,
    staticflow::capacity<64>,
    staticflow::cached_index,
    staticflow::cache_aligned<128>,
    staticflow::acquire_release>;
using PolicyCachedSeq = staticflow::spsc_queue<int,
    staticflow::capacity<64>,
    staticflow::cached_index,
    staticflow::cache_aligned<128>,
    staticflow::sequential_consistency>;

using Stage3 = staticflow::spsc_queue_seq_cst<int, 64>;
using Stage4 = staticflow::spsc_queue_acq_rel<int, 64>;
using Stage5Padded = staticflow::spsc_queue_padded<int, 64, 128>;
using Stage5Cached = staticflow::spsc_queue_cached<int, 64, 128>;

__attribute__((noinline)) bool policy_acq_push(PolicyAcq& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool policy_acq_pop(PolicyAcq& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool policy_seq_push(PolicySeq& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool policy_seq_pop(PolicySeq& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool policy_padded_push(PolicyPadded& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool policy_padded_pop(PolicyPadded& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool policy_cached_push(PolicyCached& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool policy_cached_pop(PolicyCached& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool policy_cached_seq_push(PolicyCachedSeq& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool policy_cached_seq_pop(PolicyCachedSeq& q, int& v) { return q.try_pop(v); }

__attribute__((noinline)) bool stage3_push(Stage3& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool stage3_pop(Stage3& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool stage4_push(Stage4& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool stage4_pop(Stage4& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool stage5_padded_push(Stage5Padded& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool stage5_padded_pop(Stage5Padded& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool stage5_cached_push(Stage5Cached& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool stage5_cached_pop(Stage5Cached& q, int& v) { return q.try_pop(v); }
