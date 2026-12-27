#include <staticflow/spsc_queue.hpp>

#include <memory>

staticflow::spsc_queue<std::unique_ptr<int>, staticflow::capacity<8>> queue;
