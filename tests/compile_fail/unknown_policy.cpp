#include <staticflow/spsc_queue.hpp>

struct not_a_policy {};

staticflow::spsc_queue<int, staticflow::capacity<8>, not_a_policy> queue;
