#include "staticflow/spsc_queue.hpp"

#include <array>
#include <iterator>

using Queue = staticflow::spsc_queue<int, staticflow::capacity<64>>;
using CachedQueue = staticflow::spsc_queue<int,
    staticflow::capacity<64>,
    staticflow::cached_index,
    staticflow::cache_aligned<128>>;
using SeqQueue = staticflow::spsc_queue<int,
    staticflow::capacity<64>,
    staticflow::sequential_consistency>;

__attribute__((noinline)) bool single_push(Queue& q, int v) {
    return q.try_push(v);
}

__attribute__((noinline)) bool single_pop(Queue& q, int& v) {
    return q.try_pop(v);
}

__attribute__((noinline)) std::size_t push_batch4(Queue& q, const int* first) {
    return q.try_push_batch(first, first + 4, 4);
}

__attribute__((noinline)) std::size_t consume_batch4(Queue& q, int* out) {
    std::size_t i = 0;
    return q.consume_batch(4, [&](int& value) {
        out[i++] = value;
    });
}

__attribute__((noinline)) std::size_t cached_push_batch8(CachedQueue& q, const int* first) {
    return q.try_push_batch(first, first + 8, 8);
}

__attribute__((noinline)) std::size_t cached_consume_batch8(CachedQueue& q, int* out) {
    std::size_t i = 0;
    return q.consume_batch(8, [&](int& value) {
        out[i++] = value;
    });
}

__attribute__((noinline)) std::size_t seq_push_batch4(SeqQueue& q, const int* first) {
    return q.try_push_batch(first, first + 4, 4);
}

__attribute__((noinline)) bool cached_single_push(CachedQueue& q, int v) {
    return q.try_push(v);
}
