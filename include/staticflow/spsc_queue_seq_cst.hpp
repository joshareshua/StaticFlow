#pragma once

#include <array>
#include <atomic>
#include <cstddef>

namespace staticflow {

// Bounded single-producer single-consumer queue.
// Indices are atomic and every load and store is memory_order_seq_cst.
// There is no mutex.
//
// Contract:
// - At most one thread calls try_push. That thread is the only writer of tail_.
// - At most one thread calls try_pop. That thread is the only writer of head_.
// - The producer and the consumer may run at the same time.
// - Construction of the queue happens-before either thread calls it.
// - Every call happens-before the queue is destroyed.
// - The caller keeps objects outside the queue free of data races.
//   The const T& passed to try_push and the T& passed to try_pop are the caller's.
// - T's assignment must not call try_push or try_pop on this queue.
//
// Two producers violate the contract even though tail_ is atomic.
// try_push is a load of tail_, a later store of tail_, and a plain write of a slot.
// Those are separate steps, not one atomic read-modify-write. Two producers can
// load the same tail, both write buffer_[tail], and both store the same next
// index. The slot write is then a data race on T, and one of the values is lost.
// Two consumers break head_ the same way: both read one slot and one element is
// skipped. Atomicity of each individual load and store does not make that
// compound claim of a slot atomic. Single-writer ownership does.
//
// The reserved slot from the sequential ring buffer still applies.
// Empty observation: loaded head equals loaded tail.
// Full observation: (loaded tail + 1) % N equals loaded head.
// Storage holds N objects. capacity() is the usable capacity, N - 1.
//
// An index is stored only after the corresponding element assignment returns.
// If that assignment throws, the index is unchanged, so the element is not
// published and a popped element is not retired. That keeps the index protocol
// intact. It is not a strong exception guarantee for arbitrary T: assignment
// may already have modified its left-hand side.
//
// std::atomic is neither copyable nor movable, so the implicit copy and move
// operations of this queue are unavailable.
//
// capacity() does not touch shared state. There is no empty(), full(), or
// size(). A failed try_push or try_pop is an observation of one moment, and
// the queue may change before the call returns.

template<typename T, std::size_t N>
class spsc_queue_seq_cst {
    static_assert(N >= 2,
        "spsc_queue_seq_cst reserves one slot to distinguish full from empty, so N must be at least 2");

private:
    std::array<T, N> buffer_{};

    // Consumer writes head_. Producer writes tail_. Each may read the other.
    std::atomic<std::size_t> head_{0};
    std::atomic<std::size_t> tail_{0};

public:
    bool try_push(const T& value) {
        const std::size_t tail = tail_.load(std::memory_order_seq_cst);
        const std::size_t next = (tail + 1) % N;
        const std::size_t head = head_.load(std::memory_order_seq_cst);
        if (next == head) {
            return false;
        }
        buffer_[tail] = value;
        tail_.store(next, std::memory_order_seq_cst);
        return true;
    }

    bool try_pop(T& value) {
        const std::size_t head = head_.load(std::memory_order_seq_cst);
        const std::size_t tail = tail_.load(std::memory_order_seq_cst);
        if (head == tail) {
            return false;
        }
        value = buffer_[head];
        head_.store((head + 1) % N, std::memory_order_seq_cst);
        return true;
    }

    constexpr std::size_t capacity() const noexcept {
        return N - 1;
    }
};

}  // namespace staticflow
