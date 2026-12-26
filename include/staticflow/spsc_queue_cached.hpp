#pragma once

#include <array>
#include <atomic>
#include <cstddef>

#include <staticflow/cache_alignment.hpp>

namespace staticflow {

// Padded acquire/release SPSC queue plus thread-private copies of the remote index.
//
// consumer_ holds head_ and the consumer's cached tail. Only the consumer
// reads or writes cached_tail_.
// producer_ holds tail_ and the producer's cached head. Only the producer
// reads or writes cached_head_.
// Each of those groups is aligned to Align, so the two groups occupy
// different cache-line regions.
//
// A stale cached head can only make the queue look fuller than it is.
// A stale cached tail can only make the queue look emptier than it is.
// The remote atomic is reloaded with acquire only when the cached value
// says the operation might fail. The reload is what creates the
// happens-before edge. The cached copy is not a relaxed substitute for
// that acquire load.
//
// Owner index loads stay relaxed. Publication stores stay release, and they
// still happen only after the element assignment returns.

template<typename T, std::size_t N, std::size_t Align = default_cache_alignment>
class spsc_queue_cached {
    static_assert(N >= 2,
        "spsc_queue_cached reserves one slot to distinguish full from empty, so N must be at least 2");
    static_assert(Align >= alignof(std::atomic<std::size_t>),
        "Align must cover the alignment of the atomic index");
    static_assert((Align & (Align - 1)) == 0, "Align must be a power of two");

public:
    // Public only so a layout check can name the grouping. The queue does not
    // expose consumer_ or producer_, and the cached indices stay private.
    struct alignas(Align) consumer_state {
        std::atomic<std::size_t> head{0};
        std::size_t cached_tail{0};
    };

    struct alignas(Align) producer_state {
        std::atomic<std::size_t> tail{0};
        std::size_t cached_head{0};
    };

private:
    alignas(Align) std::array<T, N> buffer_{};
    consumer_state consumer_{};
    producer_state producer_{};

public:
    bool try_push(const T& value) {
        const std::size_t tail = producer_.tail.load(std::memory_order_relaxed);
        const std::size_t next = (tail + 1) % N;
        if (next == producer_.cached_head) {
            producer_.cached_head = consumer_.head.load(std::memory_order_acquire);
            if (next == producer_.cached_head) {
                return false;
            }
        }
        buffer_[tail] = value;
        producer_.tail.store(next, std::memory_order_release);
        return true;
    }

    bool try_pop(T& value) {
        const std::size_t head = consumer_.head.load(std::memory_order_relaxed);
        if (head == consumer_.cached_tail) {
            consumer_.cached_tail = producer_.tail.load(std::memory_order_acquire);
            if (head == consumer_.cached_tail) {
                return false;
            }
        }
        value = buffer_[head];
        consumer_.head.store((head + 1) % N, std::memory_order_release);
        return true;
    }

    constexpr std::size_t capacity() const noexcept {
        return N - 1;
    }

    struct member_layout {
        std::size_t buffer_offset;
        std::size_t consumer_offset;
        std::size_t producer_offset;
        std::size_t head_offset;
        std::size_t cached_tail_offset;
        std::size_t tail_offset;
        std::size_t cached_head_offset;
    };

    // Offsets only. The indices and cached copies stay private.
    static constexpr member_layout layout() noexcept {
        return {offsetof(spsc_queue_cached, buffer_),
                offsetof(spsc_queue_cached, consumer_),
                offsetof(spsc_queue_cached, producer_),
                offsetof(spsc_queue_cached, consumer_) + offsetof(consumer_state, head),
                offsetof(spsc_queue_cached, consumer_) + offsetof(consumer_state, cached_tail),
                offsetof(spsc_queue_cached, producer_) + offsetof(producer_state, tail),
                offsetof(spsc_queue_cached, producer_) + offsetof(producer_state, cached_head)};
    }
};

}  // namespace staticflow
