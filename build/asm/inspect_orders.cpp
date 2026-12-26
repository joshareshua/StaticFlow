#include "staticflow/spsc_queue_seq_cst.hpp"
#include "staticflow/spsc_queue_acq_rel.hpp"

using Seq5 = staticflow::spsc_queue_seq_cst<int, 5>;
using Rel5 = staticflow::spsc_queue_acq_rel<int, 5>;
using Seq64 = staticflow::spsc_queue_seq_cst<int, 64>;
using Rel64 = staticflow::spsc_queue_acq_rel<int, 64>;

__attribute__((noinline)) bool seq_push5(Seq5& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool seq_pop5(Seq5& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool rel_push5(Rel5& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool rel_pop5(Rel5& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool seq_push64(Seq64& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool seq_pop64(Seq64& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool rel_push64(Rel64& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool rel_pop64(Rel64& q, int& v) { return q.try_pop(v); }
