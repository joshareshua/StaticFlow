#include <staticflow/spsc_queue.hpp>

staticflow::spsc_queue<int,
    staticflow::capacity<8>,
    staticflow::padded,
    staticflow::cache_aligned<128>> queue;
