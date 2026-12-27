#include <staticflow/spsc_queue.hpp>

staticflow::spsc_queue<int,
    staticflow::capacity<8>,
    staticflow::acquire_release,
    staticflow::sequential_consistency> queue;
