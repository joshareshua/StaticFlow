#pragma once

#include <cstddef>
#include <mutex>

#include <staticflow/ring_buffer.hpp>

namespace staticflow {

// Thread-safe bounded queue. One mutex guards one ring_buffer.
//
// The critical section is the entire ring-buffer operation: the full or empty
// check, the element assignment, and the index update. lock_guard keeps the
// mutex owned across all three. They are not separate critical sections.
//
// empty() and full() return snapshots. Each locks, reads, and unlocks before
// returning, so the answer can be stale as soon as the caller sees it.
// This is not one compound operation, and it is not reliable:
//
//   if (!queue.full())
//       queue.try_push(value);
//
// Another thread can fill or drain the queue between the two calls.
// try_push and try_pop are the operations that check and modify together.
//
// Both return false when the buffer is full or empty, and both can still
// block while acquiring the mutex. The try_ prefix is not a lock-free or
// wait-free progress guarantee.
//
// If T's assignment throws, stack unwinding runs ~lock_guard and unlocks.
// The ring buffer advances an index only after assignment returns, so a throw
// leaves head_ and tail_ unchanged. That preserves the index invariants.
// It is not a strong exception guarantee for arbitrary T: assignment may
// already have modified its left-hand side. lock() may throw
// std::system_error, so the locking operations are not noexcept.
//
// mutex_ is mutable. empty() and full() are logically const — they do not
// change the queued elements — but locking a std::mutex is a non-const
// operation on that member.
//
// std::mutex cannot be copied or moved, so the implicit copy and move
// operations of mutex_queue are unavailable. capacity() does not lock.
// It reports the ring buffer's usable capacity, N - 1, which does not
// depend on mutable queue state. The indexes inside the ring buffer are
// ordinary integers. They do not need to be atomic: every access to them
// happens while this mutex is held, and unlock synchronizes with the next
// successful lock.

template<typename T, std::size_t N>
class mutex_queue {
private:
    ring_buffer<T, N> buffer_;
    mutable std::mutex mutex_;

public:
    bool try_push(const T& value) {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.try_push(value);
    }

    bool try_pop(T& value) {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.try_pop(value);
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.empty();
    }

    bool full() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.full();
    }

    // Compile-time usable capacity. No mutex: N - 1 does not change.
    constexpr std::size_t capacity() const noexcept {
        return buffer_.capacity();
    }
};

}  // namespace staticflow
