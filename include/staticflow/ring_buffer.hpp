#pragma once

#include <array>
#include <cstddef>

namespace staticflow {

// Sequential fixed-capacity FIFO. Not thread-safe: head_, tail_, and buffer_
// are ordinary objects. Concurrent use is a data race.
//
// head_ is the next element to consume. tail_ is the next slot to fill.
// Both start at 0 and stay in [0, N). Ordering is FIFO.
//
// One slot is reserved so two indexes can tell full from empty:
//   empty: head_ == tail_
//   full:  (tail_ + 1) % N == head_
// Storage holds N objects. Usable capacity is N - 1, which capacity() reports.
//
// buffer_{} value-initializes every slot at construction, so T must be
// DefaultConstructible. try_push and try_pop assign into objects that already
// exist, so T must be copy-assignable. The queue itself does not allocate.
// An assignment of T may still allocate (for example std::string).
//
// try_pop removes an element only logically. It does not destroy the object
// in that slot. The T stays alive until a later assignment overwrites it or
// the ring_buffer is destroyed.
//
// An index advances only after the corresponding assignment returns. If that
// assignment throws, head_ and tail_ are unchanged, so the empty/full range
// is unchanged. This is not a strong exception guarantee for arbitrary T:
// a throwing assignment may already have modified its left-hand side.
// Preserving the index invariants is not the same as preserving every
// observable state of the objects involved in the assignment.

template<typename T, std::size_t N>
class ring_buffer {
    static_assert(N >= 2,
        "ring_buffer reserves one slot to distinguish full from empty, so N must be at least 2");

private:
    std::array<T, N> buffer_{};
    std::size_t head_{0};
    std::size_t tail_{0};

public:
    bool empty() const noexcept {
        return head_ == tail_;
    }

    bool full() const noexcept {
        return (tail_ + 1) % N == head_;
    }

    bool try_push(const T& value) {
        if (full()) {
            return false;
        }
        buffer_[tail_] = value;
        tail_ = (tail_ + 1) % N;
        return true;
    }

    bool try_pop(T& value) {
        if (empty()) {
            return false;
        }
        value = buffer_[head_];
        head_ = (head_ + 1) % N;
        return true;
    }

    // Number of elements that can be stored. The array length N is one larger.
    constexpr std::size_t capacity() const noexcept {
        return N - 1;
    }
};

}  // namespace staticflow
