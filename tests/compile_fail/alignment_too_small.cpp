#include <staticflow/spsc_queue.hpp>

staticflow::spsc_queue<int, staticflow::capacity<8>, staticflow::cache_aligned<1>> queue;
