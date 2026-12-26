#include "staticflow/spsc_queue_seq_cst.hpp"

using Queue5 = staticflow::spsc_queue_seq_cst<int, 5>;
using Queue64 = staticflow::spsc_queue_seq_cst<int, 64>;

__attribute__((noinline))
bool push_five(Queue5& q, const int& v) { return q.try_push(v); }

__attribute__((noinline))
bool pop_five(Queue5& q, int& v) { return q.try_pop(v); }

__attribute__((noinline))
bool push_pow2(Queue64& q, const int& v) { return q.try_push(v); }

__attribute__((noinline))
bool pop_pow2(Queue64& q, int& v) { return q.try_pop(v); }
