#include <staticflow/spsc_queue.hpp>

staticflow::spsc_queue<int,
    staticflow::capacity<8>,
    staticflow::cached_index,
    staticflow::uncached_index> queue;
