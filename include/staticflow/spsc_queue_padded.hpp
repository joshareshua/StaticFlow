#pragma once

#include <array>
#include <atomic>
#include <cstddef>

#include <staticflow/cache_alignment.hpp>

namespace staticflow {

// Stage 4 acquire/release SPSC queue. The only change is layout.
// buffer_, head_, and tail_ each start on an Align boundary, so the
// consumer-owned head_ and the producer-owned tail_ occupy different
// cache-line regions when Align is at least the hardware line size.
//
// Memory orders, the reserved slot, and the concurrency contract are the
// Stage 4 ones. Align must be a power of two.

template<typename T, std::size_t N, std::size_t Align = default_cache_alignment>
class spsc_queue_padded {
    static_assert(N >= 2,
        "spsc_queue_padded reserves one slot to distinguish full from empty, so N must be at least 2");
    static_assert(Align >= alignof(std::atomic<std::size_t>),
        "Align must cover the alignment of the atomic index");
    static_assert((Align & (Align - 1)) == 0, "Align must be a power of two");

private:
    alignas(Align) std::array<T, N> buffer_{};
    alignas(Align) std::atomic<std::size_t> head_{0};
    alignas(Align) std::atomic<std::size_t> tail_{0};

public:
    bool try_push(const T& value) {
        const std::size_t tail = tail_.load(std::memory_order_relaxed);
        const std::size_t next = (tail + 1) % N;
        if (next == head_.load(std::memory_order_acquire)) {
            return false;
        }
        buffer_[tail] = value;
        tail_.store(next, std::memory_order_release);
        return true;
    }

    bool try_pop(T& value) {
        const std::size_t head = head_.load(std::memory_order_relaxed);
        if (head == tail_.load(std::memory_order_acquire)) {
            return false;
        }
        value = buffer_[head];
        head_.store((head + 1) % N, std::memory_order_release);
        return true;
    }

    constexpr std::size_t capacity() const noexcept {
        return N - 1;
    }

    struct member_layout {
        std::size_t buffer_offset;
        std::size_t head_offset;
        std::size_t tail_offset;
    };

    // Offsets only. The indices themselves stay private.
    static constexpr member_layout layout() noexcept {
        return {offsetof(spsc_queue_padded, buffer_),
                offsetof(spsc_queue_padded, head_),
                offsetof(spsc_queue_padded, tail_)};
    }
};

}  // namespace staticflow
