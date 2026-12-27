#pragma once

#include <atomic>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

#include <staticflow/detail/index_state.hpp>
#include <staticflow/detail/policy_traits.hpp>
#include <staticflow/policies.hpp>

namespace staticflow::detail {

// One slot of raw storage. alignas(T) covers over-aligned T, and the array
// extent is sizeof(T), so the slot stride is a multiple of alignof(T).
template<typename T>
struct raw_slot {
    alignas(T) std::byte bytes[sizeof(T)];
};

template<typename T, std::size_t N, std::size_t Align>
struct raw_storage {
    alignas(Align) raw_slot<T> buffer[N];
};

}  // namespace staticflow::detail

namespace staticflow {

// Policy-based SPSC queue with explicit object lifetime.
// Policies may appear in any order. Omitted categories use:
//   storage 64, uncached_index, unpadded, acquire_release.
//
// Storage holds N slots. One slot stays reserved, so capacity() is N - 1.
// A slot contains a live T only while its index is in [head, tail).
//
// Contract:
// - At most one thread calls the producer operations: try_emplace, try_push.
// - At most one thread calls the consumer operations: front, pop, try_pop.
// - Construction of the queue happens-before either thread calls it.
// - Concurrent access happens-before destruction of the queue.
// - The caller keeps objects outside the queue free of data races.
// - T's constructor, assignment, and destructor must not call operations on
//   this queue.
//
// front() and pop() are consumer-only. A pointer returned by front() remains
// valid until the consumer destroys that element through pop() or try_pop().
// pop() requires that the consumer has observed a live front element.
//
// The queue is neither copyable nor movable. Transferring a live queue would
// race with the SPSC ownership of head and tail.
//
// Destruction destroys every remaining live element. Concurrent access must
// already have stopped.

template<typename T, typename... Policies>
class spsc_queue {
    using traits = detail::policy_traits<Policies...>;

    static_assert(traits::unknown_count == 0,
        "spsc_queue: unknown policy type");
    static_assert(traits::capacity_count <= 1,
        "spsc_queue: duplicate capacity policy");
    static_assert(traits::index_count <= 1,
        "spsc_queue: duplicate or conflicting index policy");
    static_assert(traits::layout_count <= 1,
        "spsc_queue: duplicate or conflicting layout policy");
    static_assert(traits::order_count <= 1,
        "spsc_queue: duplicate or conflicting memory-order policy");
    static_assert(traits::storage >= 2,
        "spsc_queue: capacity is the storage size and must be at least 2");
    static_assert(!traits::padded || traits::alignment_is_power_of_two,
        "spsc_queue: cache alignment must be a power of two");
    static_assert(!traits::padded
            || traits::alignment >= alignof(std::atomic<std::size_t>),
        "spsc_queue: cache alignment is smaller than the atomic index alignment");
    static_assert(std::is_object_v<T>,
        "spsc_queue: T must be an object type");
    static_assert(std::is_destructible_v<T>,
        "spsc_queue: T must be destructible");
    static_assert(std::is_nothrow_destructible_v<T>,
        "spsc_queue: T must have a non-throwing destructor");

    static constexpr std::size_t storage = traits::storage;
    static constexpr bool cached = traits::cached;
    static constexpr bool padded = traits::padded;
    static constexpr bool sequential = traits::sequential;
    static constexpr std::size_t slot_alignment = alignof(T);
    static constexpr std::size_t buffer_alignment =
        padded && traits::alignment > slot_alignment ? traits::alignment : slot_alignment;

    static constexpr std::memory_order owner_load_order =
        sequential ? std::memory_order_seq_cst : std::memory_order_relaxed;
    static constexpr std::memory_order remote_load_order =
        sequential ? std::memory_order_seq_cst : std::memory_order_acquire;
    static constexpr std::memory_order publish_order =
        sequential ? std::memory_order_seq_cst : std::memory_order_release;

    using storage_type = detail::raw_storage<T, storage, buffer_alignment>;

    using indices_type = std::conditional_t<cached,
        std::conditional_t<padded,
            detail::padded_cached_indices<traits::alignment>,
            detail::unpadded_cached_indices>,
        std::conditional_t<padded,
            detail::padded_indices<traits::alignment>,
            detail::unpadded_indices>>;

    storage_type storage_{};
    indices_type indices_{};

    std::atomic<std::size_t>& head_atomic() noexcept {
        if constexpr (cached && padded) {
            return indices_.consumer.head;
        } else {
            return indices_.head;
        }
    }

    std::atomic<std::size_t>& tail_atomic() noexcept {
        if constexpr (cached && padded) {
            return indices_.producer.tail;
        } else {
            return indices_.tail;
        }
    }

    std::size_t& cached_head() noexcept {
        if constexpr (padded) {
            return indices_.producer.cached_head;
        } else {
            return indices_.cached_head;
        }
    }

    std::size_t& cached_tail() noexcept {
        if constexpr (padded) {
            return indices_.consumer.cached_tail;
        } else {
            return indices_.cached_tail;
        }
    }

    // Pointer to slot storage. This is not a pointer to a live T.
    T* slot_storage(std::size_t index) noexcept {
        return reinterpret_cast<T*>(storage_.buffer[index].bytes);
    }

    // Pointer to the live T in a published slot. The consumer may use this
    // only after observing the publication of that slot.
    T* live_element(std::size_t index) noexcept {
        return std::launder(slot_storage(index));
    }

    bool producer_has_slot(std::size_t next) noexcept {
        if constexpr (cached) {
            if (next == cached_head()) {
                cached_head() = head_atomic().load(remote_load_order);
                if (next == cached_head()) {
                    return false;
                }
            }
            return true;
        } else {
            return next != head_atomic().load(remote_load_order);
        }
    }

    bool consumer_has_element(std::size_t head) noexcept {
        if constexpr (cached) {
            if (head == cached_tail()) {
                cached_tail() = tail_atomic().load(remote_load_order);
                if (head == cached_tail()) {
                    return false;
                }
            }
            return true;
        } else {
            return head != tail_atomic().load(remote_load_order);
        }
    }

    void destroy_remaining() noexcept {
        std::size_t head = head_atomic().load(std::memory_order_relaxed);
        const std::size_t tail = tail_atomic().load(std::memory_order_relaxed);
        while (head != tail) {
            std::destroy_at(live_element(head));
            head = (head + 1) % storage;
        }
    }

    // The consumer has already observed a live element at head.
    void retire_front(std::size_t head) noexcept {
        std::destroy_at(live_element(head));
        head_atomic().store((head + 1) % storage, publish_order);
    }

public:
    static constexpr std::size_t storage_size = storage;
    static constexpr bool uses_cached_index = cached;
    static constexpr bool uses_padded_layout = padded;
    static constexpr bool uses_sequential_consistency = sequential;
    static constexpr std::size_t cache_alignment = padded ? traits::alignment : 0;
    static constexpr std::size_t element_alignment = slot_alignment;

    spsc_queue() = default;
    spsc_queue(const spsc_queue&) = delete;
    spsc_queue(spsc_queue&&) = delete;
    spsc_queue& operator=(const spsc_queue&) = delete;
    spsc_queue& operator=(spsc_queue&&) = delete;

    ~spsc_queue() {
        destroy_remaining();
    }

    // Constructs T in the next free slot from args. If construction throws,
    // the tail is not published and the slot remains unused.
    template<typename... Args>
        requires std::constructible_from<T, Args...>
    bool try_emplace(Args&&... args)
        noexcept(std::is_nothrow_constructible_v<T, Args...>) {
        const std::size_t tail = tail_atomic().load(owner_load_order);
        const std::size_t next = (tail + 1) % storage;
        if (!producer_has_slot(next)) {
            return false;
        }

        std::construct_at(slot_storage(tail), std::forward<Args>(args)...);
        tail_atomic().store(next, publish_order);
        return true;
    }

    bool try_push(const T& value)
        requires std::copy_constructible<T>
    {
        return try_emplace(value);
    }

    bool try_push(T&& value)
        requires std::move_constructible<T>
    {
        return try_emplace(std::move(value));
    }

    // Consumer-only. Returns a pointer to the live front element, or nullptr
    // if this observation finds the queue empty. The pointer stays valid until
    // the consumer destroys that element.
    T* front() noexcept {
        const std::size_t head = head_atomic().load(owner_load_order);
        if (!consumer_has_element(head)) {
            return nullptr;
        }
        return live_element(head);
    }

    // Consumer-only. Precondition: the consumer has observed a live front
    // element, typically by a non-null result from front(). Destroys that
    // element and publishes the advanced head.
    void pop() noexcept {
        const std::size_t head = head_atomic().load(owner_load_order);
        const bool has_element = consumer_has_element(head);
        assert(has_element);
        if (!has_element) {
            return;
        }
        retire_front(head);
    }

    bool try_pop(T& output)
        requires std::is_move_assignable_v<T> || std::is_copy_assignable_v<T>
    {
        const std::size_t head = head_atomic().load(owner_load_order);
        if (!consumer_has_element(head)) {
            return false;
        }
        T* element = live_element(head);
        if constexpr (std::is_move_assignable_v<T>) {
            output = std::move(*element);
        } else {
            output = *element;
        }
        retire_front(head);
        return true;
    }

    constexpr std::size_t capacity() const noexcept {
        return storage - 1;
    }

    struct member_layout {
        std::size_t buffer_offset;
        std::size_t head_offset;
        std::size_t tail_offset;
        std::size_t cached_tail_offset;
        std::size_t cached_head_offset;
        std::size_t slot_stride;
    };

    static constexpr member_layout layout() noexcept {
        member_layout result{};
        result.buffer_offset = offsetof(spsc_queue, storage_)
            + offsetof(storage_type, buffer);
        result.slot_stride = sizeof(detail::raw_slot<T>);
        if constexpr (cached && padded) {
            result.head_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, consumer)
                + offsetof(typename indices_type::consumer_state, head);
            result.cached_tail_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, consumer)
                + offsetof(typename indices_type::consumer_state, cached_tail);
            result.tail_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, producer)
                + offsetof(typename indices_type::producer_state, tail);
            result.cached_head_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, producer)
                + offsetof(typename indices_type::producer_state, cached_head);
        } else if constexpr (cached) {
            result.head_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, head);
            result.cached_tail_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, cached_tail);
            result.tail_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, tail);
            result.cached_head_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, cached_head);
        } else {
            result.head_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, head);
            result.tail_offset = offsetof(spsc_queue, indices_)
                + offsetof(indices_type, tail);
        }
        return result;
    }
};

}  // namespace staticflow
