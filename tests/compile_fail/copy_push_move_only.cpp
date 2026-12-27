#include <staticflow/spsc_queue.hpp>

#include <memory>

void push_lvalue() {
    staticflow::spsc_queue<std::unique_ptr<int>, staticflow::capacity<4>> queue;
    std::unique_ptr<int> value = std::make_unique<int>(1);
    queue.try_push(value);
}
