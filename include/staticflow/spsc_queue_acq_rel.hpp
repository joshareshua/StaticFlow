#pragma once

#include <array>
#include <atomic>
#include <cstddef>

namespace staticflow {

// Bounded single-producer single-consumer queue.
// Same reserved-slot algorithm as spsc_queue_seq_cst. Only the memory orders differ.
//
// The owner loads its own index with memory_order_relaxed. It is the only writer
// of that index, so the load observes its own previous store.
// The remote index is loaded with memory_order_acquire.
// The owner publishes its new index with memory_order_release, and only after
// the element assignment has returned.
//
// Contract:
// - At most one thread calls try_push. That thread is the only writer of tail_.
// - At most one thread calls try_pop. That thread is the only writer of head_.
// - The producer and the consumer may run at the same time.
// - Construction of the queue happens-before either thread calls it.
// - Every call happens-before the queue is destroyed.
// - The caller keeps objects outside the queue free of data races.
// - T's assignment must not call try_push or try_pop on this queue.
//
// A failed try_push or try_pop may have observed a stale remote index.
// false means the observed indices met the full or empty test. It does not mean
// the queue is still full or empty when the call returns, and it does not
// promise that the remote index was the latest store.
//
// capacity() does not touch shared state. There is no empty(), full(), or size().
// std::atomic is neither copyable nor movable, so this queue is neither.

template<typename T, std::size_t N>
class spsc_queue_acq_rel {
    static_assert(N >= 2,
        "spsc_queue_acq_rel reserves one slot to distinguish full from empty, so N must be at least 2");

private:
    std::array<T, N> buffer_{};

    // Consumer writes head_. Producer writes tail_. Each may read the other.
    std::atomic<std::size_t> head_{0};
    std::atomic<std::size_t> tail_{0};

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
};

}  // namespace staticflow
