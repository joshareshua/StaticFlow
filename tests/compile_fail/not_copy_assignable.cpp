#include <staticflow/spsc_queue_stage6.hpp>

#include <memory>

staticflow::spsc_queue_stage6<std::unique_ptr<int>, staticflow::capacity<8>> queue;
