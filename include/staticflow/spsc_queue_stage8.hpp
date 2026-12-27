#pragma once

#include <atomic>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

#include <staticflow/detail/index_state.hpp>
#include <staticflow/detail/policy_traits.hpp>
#include <staticflow/detail/raw_storage.hpp>
#include <staticflow/policies.hpp>

namespace staticflow {

// Stage 8 SPSC queue baseline with batch publication.
// Policies may appear in any order. Omitted categories use:
//   storage 64, uncached_index, unpadded, acquire_release, batch 32.
//
// Storage holds N slots. One slot stays reserved, so capacity() is N - 1.
// A slot contains a live T only while its index is in [head, tail).
//
// Contract:
// - At most one thread calls the producer operations: try_emplace, try_push,
//   try_push_batch.
// - At most one thread calls the consumer operations: front, pop, try_pop,
//   consume_batch.
// - A consume_batch callback must not call operations on this queue and must
//   not retain a reference to the element after the callback returns.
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
class spsc_queue_stage8 {
    using traits = detail::policy_traits<Policies...>;

    static_assert(traits::unknown_count == 0,
        "spsc_queue_stage8: unknown policy type");
    static_assert(traits::capacity_count <= 1,
        "spsc_queue_stage8: duplicate capacity policy");
    static_assert(traits::index_count <= 1,
        "spsc_queue_stage8: duplicate or conflicting index policy");
    static_assert(traits::layout_count <= 1,
        "spsc_queue_stage8: duplicate or conflicting layout policy");
    static_assert(traits::order_count <= 1,
        "spsc_queue_stage8: duplicate or conflicting memory-order policy");
    static_assert(traits::batch_count <= 1,
        "spsc_queue_stage8: duplicate batch policy");
    static_assert(traits::batch >= 1,
        "spsc_queue_stage8: batch size must be at least 1");
    static_assert(traits::storage >= 2,
        "spsc_queue_stage8: capacity is the storage size and must be at least 2");
    static_assert(!traits::padded || traits::alignment_is_power_of_two,
        "spsc_queue_stage8: cache alignment must be a power of two");
    static_assert(!traits::padded
            || traits::alignment >= alignof(std::atomic<std::size_t>),
        "spsc_queue_stage8: cache alignment is smaller than the atomic index alignment");
    static_assert(std::is_object_v<T>,
        "spsc_queue_stage8: T must be an object type");
    static_assert(std::is_destructible_v<T>,
        "spsc_queue_stage8: T must be destructible");
    static_assert(std::is_nothrow_destructible_v<T>,
        "spsc_queue_stage8: T must have a non-throwing destructor");

    static constexpr std::size_t storage = traits::storage;
    static constexpr bool cached = traits::cached;
    static constexpr bool padded = traits::padded;
    static constexpr bool sequential = traits::sequential;
    static constexpr std::size_t slot_alignment = alignof(T);
    static constexpr std::size_t buffer_alignment =
        padded && traits::alignment > slot_alignment ? traits::alignment : slot_alignment;
    static constexpr std::size_t batch_limit = traits::batch;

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

    static constexpr std::size_t free_slots(std::size_t head, std::size_t tail) noexcept {
        return (head + storage - tail - 1) % storage;
    }

    static constexpr std::size_t occupied_slots(std::size_t head, std::size_t tail) noexcept {
        return (tail + storage - head) % storage;
    }

    std::size_t producer_available(std::size_t tail, std::size_t want) noexcept {
        if (want == 0) {
            return 0;
        }
        if constexpr (cached) {
            std::size_t available = free_slots(cached_head(), tail);
            if (available < want) {
                cached_head() = head_atomic().load(remote_load_order);
                available = free_slots(cached_head(), tail);
            }
            return available;
        } else {
            return free_slots(head_atomic().load(remote_load_order), tail);
        }
    }

    std::size_t consumer_available(std::size_t head, std::size_t want) noexcept {
        if (want == 0) {
            return 0;
        }
        if constexpr (cached) {
            std::size_t available = occupied_slots(head, cached_tail());
            if (available < want) {
                cached_tail() = tail_atomic().load(remote_load_order);
                available = occupied_slots(head, cached_tail());
            }
            return available;
        } else {
            return occupied_slots(head, tail_atomic().load(remote_load_order));
        }
    }

    void publish_tail(std::size_t tail, std::size_t count) noexcept {
        tail_atomic().store((tail + count) % storage, publish_order);
    }

    void publish_head(std::size_t head, std::size_t count) noexcept {
        head_atomic().store((head + count) % storage, publish_order);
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
    static constexpr std::size_t default_batch_size = batch_limit;

    spsc_queue_stage8() = default;
    spsc_queue_stage8(const spsc_queue_stage8&) = delete;
    spsc_queue_stage8(spsc_queue_stage8&&) = delete;
    spsc_queue_stage8& operator=(const spsc_queue_stage8&) = delete;
    spsc_queue_stage8& operator=(spsc_queue_stage8&&) = delete;

    ~spsc_queue_stage8() {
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

    // Pushes at most default_batch_size elements from [first, last).
    // Returns the number of elements constructed and published.
    template<std::forward_iterator It>
        requires std::constructible_from<T, std::iter_reference_t<It>>
    std::size_t try_push_batch(It first, It last) {
        return try_push_batch(first, last, batch_limit);
    }

    // Pushes at most max_count elements from [first, last), limited by the
    // currently available slots. Constructs each accepted element in place,
    // then publishes the final tail once.
    //
    // One release store of the final tail publishes every construction that
    // sequenced-before that store. The consumer's acquire load of tail
    // synchronizes-with that store and therefore observes those constructions.
    //
    // If construction throws after a prefix has been constructed, that prefix
    // is published before the exception is propagated.
    template<std::forward_iterator It>
        requires std::constructible_from<T, std::iter_reference_t<It>>
    std::size_t try_push_batch(It first, It last, std::size_t max_count) {
        if (max_count == 0 || first == last) {
            return 0;
        }

        const std::size_t tail = tail_atomic().load(owner_load_order);
        const std::size_t available = producer_available(tail, max_count);
        std::size_t built = 0;
        try {
            while (built < max_count && built < available && first != last) {
                std::construct_at(slot_storage((tail + built) % storage), *first);
                ++built;
                ++first;
            }
        } catch (...) {
            if (built != 0) {
                publish_tail(tail, built);
            }
            throw;
        }
        if (built != 0) {
            publish_tail(tail, built);
        }
        return built;
    }

    // Consumes at most default_batch_size available elements.
    template<typename F>
        requires std::invocable<F&, T&>
    std::size_t consume_batch(F&& callback) {
        return consume_batch(batch_limit, std::forward<F>(callback));
    }

    // Consumes at most max_count available elements. The callback receives a
    // reference to each live element. After a successful callback, that
    // element is destroyed. The final head is published once.
    //
    // One release store of the final head publishes every destruction that
    // sequenced-before that store. The producer's acquire load of head
    // synchronizes-with that store and may reuse those slots.
    //
    // If the callback throws, every previously consumed element has already
    // been destroyed, that prefix is published, and the throwing element
    // remains alive. The callback may have modified the throwing element.
    template<typename F>
        requires std::invocable<F&, T&>
    std::size_t consume_batch(std::size_t max_count, F&& callback) {
        if (max_count == 0) {
            return 0;
        }

        const std::size_t head = head_atomic().load(owner_load_order);
        const std::size_t available = consumer_available(head, max_count);
        const std::size_t limit = max_count < available ? max_count : available;
        std::size_t consumed = 0;
        try {
            while (consumed < limit) {
                T* element = live_element((head + consumed) % storage);
                callback(*element);
                std::destroy_at(element);
                ++consumed;
            }
        } catch (...) {
            if (consumed != 0) {
                publish_head(head, consumed);
            }
            throw;
        }
        if (consumed != 0) {
            publish_head(head, consumed);
        }
        return consumed;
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
        result.buffer_offset = offsetof(spsc_queue_stage8, storage_)
            + offsetof(storage_type, buffer);
        result.slot_stride = sizeof(detail::raw_slot<T>);
        if constexpr (cached && padded) {
            result.head_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, consumer)
                + offsetof(typename indices_type::consumer_state, head);
            result.cached_tail_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, consumer)
                + offsetof(typename indices_type::consumer_state, cached_tail);
            result.tail_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, producer)
                + offsetof(typename indices_type::producer_state, tail);
            result.cached_head_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, producer)
                + offsetof(typename indices_type::producer_state, cached_head);
        } else if constexpr (cached) {
            result.head_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, head);
            result.cached_tail_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, cached_tail);
            result.tail_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, tail);
            result.cached_head_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, cached_head);
        } else {
            result.head_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, head);
            result.tail_offset = offsetof(spsc_queue_stage8, indices_)
                + offsetof(indices_type, tail);
        }
        return result;
    }
};

}  // namespace staticflow
