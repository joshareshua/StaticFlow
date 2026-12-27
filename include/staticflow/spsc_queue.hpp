#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <type_traits>

#include <staticflow/detail/policy_traits.hpp>
#include <staticflow/policies.hpp>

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

template<typename T, std::size_t N>
struct plain_storage {
    std::array<T, N> buffer{};
};

template<typename T, std::size_t N, std::size_t Align>
struct aligned_storage {
    alignas(Align) std::array<T, N> buffer{};
};

}  // namespace staticflow::detail

namespace staticflow {

// Policy-based SPSC queue. Policies may appear in any order.
// Omitted categories use:
//   storage 64, uncached_index, unpadded, acquire_release.
//
// The reserved-slot protocol and the single-producer single-consumer contract
// are the same as the earlier queues. Element storage is still a
// default-constructed std::array, so T must be default-constructible and
// copy-assignable.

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
    static_assert(std::is_default_constructible_v<T>,
        "spsc_queue: T must be default constructible");
    static_assert(std::is_copy_assignable_v<T>,
        "spsc_queue: T must be copy assignable");

    static constexpr std::size_t storage = traits::storage;
    static constexpr bool cached = traits::cached;
    static constexpr bool padded = traits::padded;
    static constexpr bool sequential = traits::sequential;

    static constexpr std::memory_order owner_load_order =
        sequential ? std::memory_order_seq_cst : std::memory_order_relaxed;
    static constexpr std::memory_order remote_load_order =
        sequential ? std::memory_order_seq_cst : std::memory_order_acquire;
    static constexpr std::memory_order publish_order =
        sequential ? std::memory_order_seq_cst : std::memory_order_release;

    using storage_type = std::conditional_t<padded,
        detail::aligned_storage<T, storage, traits::alignment>,
        detail::plain_storage<T, storage>>;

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
        } else if constexpr (cached) {
            return indices_.head;
        } else {
            return indices_.head;
        }
    }

    std::atomic<std::size_t>& tail_atomic() noexcept {
        if constexpr (cached && padded) {
            return indices_.producer.tail;
        } else if constexpr (cached) {
            return indices_.tail;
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

public:
    static constexpr std::size_t storage_size = storage;
    static constexpr bool uses_cached_index = cached;
    static constexpr bool uses_padded_layout = padded;
    static constexpr bool uses_sequential_consistency = sequential;
    static constexpr std::size_t cache_alignment = padded ? traits::alignment : 0;

    bool try_push(const T& value) {
        const std::size_t tail = tail_atomic().load(owner_load_order);
        const std::size_t next = (tail + 1) % storage;

        if constexpr (cached) {
            if (next == cached_head()) {
                cached_head() = head_atomic().load(remote_load_order);
                if (next == cached_head()) {
                    return false;
                }
            }
        } else if (next == head_atomic().load(remote_load_order)) {
            return false;
        }

        storage_.buffer[tail] = value;
        tail_atomic().store(next, publish_order);
        return true;
    }

    bool try_pop(T& value) {
        const std::size_t head = head_atomic().load(owner_load_order);

        if constexpr (cached) {
            if (head == cached_tail()) {
                cached_tail() = tail_atomic().load(remote_load_order);
                if (head == cached_tail()) {
                    return false;
                }
            }
        } else if (head == tail_atomic().load(remote_load_order)) {
            return false;
        }

        value = storage_.buffer[head];
        head_atomic().store((head + 1) % storage, publish_order);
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
    };

    // Offsets only. Indices and cached copies stay private.
    static constexpr member_layout layout() noexcept {
        member_layout result{};
        result.buffer_offset = offsetof(spsc_queue, storage_)
            + offsetof(storage_type, buffer);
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
