#include "staticflow/spsc_queue_padded.hpp"
#include "staticflow/spsc_queue_cached.hpp"

using Padded = staticflow::spsc_queue_padded<int, 64>;
using Cached = staticflow::spsc_queue_cached<int, 64>;

__attribute__((noinline)) bool padded_push(Padded& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool padded_pop(Padded& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool cached_push(Cached& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool cached_pop(Cached& q, int& v) { return q.try_pop(v); }
