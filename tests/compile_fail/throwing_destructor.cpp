#include <staticflow/spsc_queue.hpp>

struct Bad {
    ~Bad() noexcept(false) {}
};

staticflow::spsc_queue<Bad, staticflow::capacity<4>> queue;
