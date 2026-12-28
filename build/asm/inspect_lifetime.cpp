#include "staticflow/spsc_queue.hpp"
#include "staticflow/spsc_queue_stage6.hpp"

#include <string>
#include <utility>

using Stage7 = staticflow::spsc_queue<int, staticflow::capacity<64>>;
using Stage7Cached = staticflow::spsc_queue<int,
    staticflow::capacity<64>,
    staticflow::cached_index,
    staticflow::cache_aligned<128>>;
using Stage6 = staticflow::spsc_queue_stage6<int, staticflow::capacity<64>>;
using Stage7String = staticflow::spsc_queue<std::string, staticflow::capacity<8>>;

__attribute__((noinline)) bool stage7_emplace(Stage7& q, int v) { return q.try_emplace(v); }
__attribute__((noinline)) bool stage7_push_copy(Stage7& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) int* stage7_front(Stage7& q) { return q.front(); }
__attribute__((noinline)) void stage7_pop(Stage7& q) { q.pop(); }
__attribute__((noinline)) bool stage7_try_pop(Stage7& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool stage7_cached_emplace(Stage7Cached& q, int v) { return q.try_emplace(v); }
__attribute__((noinline)) int* stage7_cached_front(Stage7Cached& q) { return q.front(); }
__attribute__((noinline)) void stage7_cached_pop(Stage7Cached& q) { q.pop(); }
__attribute__((noinline)) bool stage6_push(Stage6& q, const int& v) { return q.try_push(v); }
__attribute__((noinline)) bool stage6_pop(Stage6& q, int& v) { return q.try_pop(v); }
__attribute__((noinline)) bool stage7_string_emplace(Stage7String& q, const char* s) {
    return q.try_emplace(s);
}
__attribute__((noinline)) std::string* stage7_string_front(Stage7String& q) { return q.front(); }
__attribute__((noinline)) void stage7_string_pop(Stage7String& q) { q.pop(); }
