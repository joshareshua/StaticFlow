#include <staticflow/spsc_queue.hpp>

staticflow::spsc_queue<int,
    staticflow::capacity<8>,
    staticflow::unpadded,
    staticflow::cache_aligned<128>> queue;
