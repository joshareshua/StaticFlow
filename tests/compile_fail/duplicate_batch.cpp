#include <staticflow/spsc_queue.hpp>

staticflow::spsc_queue<int, staticflow::batch<8>, staticflow::batch<16>> queue;
