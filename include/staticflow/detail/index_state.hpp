#pragma once

#include <atomic>
#include <cstddef>

namespace staticflow::detail {

struct unpadded_indices {
    std::atomic<std::size_t> head{0};
    std::atomic<std::size_t> tail{0};
};

template<std::size_t Align>
struct padded_indices {
    alignas(Align) std::atomic<std::size_t> head{0};
    alignas(Align) std::atomic<std::size_t> tail{0};
};

struct unpadded_cached_indices {
    std::atomic<std::size_t> head{0};
    std::size_t cached_tail{0};
    std::atomic<std::size_t> tail{0};
    std::size_t cached_head{0};
};

template<std::size_t Align>
struct padded_cached_indices {
    struct alignas(Align) consumer_state {
        std::atomic<std::size_t> head{0};
        std::size_t cached_tail{0};
    };
    struct alignas(Align) producer_state {
        std::atomic<std::size_t> tail{0};
        std::size_t cached_head{0};
    };

    consumer_state consumer{};
    producer_state producer{};
};

}  // namespace staticflow::detail
