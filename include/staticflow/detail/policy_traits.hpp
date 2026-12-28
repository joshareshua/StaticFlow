#pragma once

#include <cstddef>
#include <type_traits>

#include <staticflow/cache_alignment.hpp>
#include <staticflow/policies.hpp>

namespace staticflow::detail {

inline constexpr std::size_t default_storage_size = 64;
inline constexpr std::size_t default_batch_size = 32;

template<typename P>
inline constexpr bool is_capacity_v = false;
template<std::size_t N>
inline constexpr bool is_capacity_v<capacity<N>> = true;

template<typename P>
inline constexpr std::size_t capacity_storage_v = 0;
template<std::size_t N>
inline constexpr std::size_t capacity_storage_v<capacity<N>> = N;

template<typename P>
inline constexpr bool is_cached_v = std::is_same_v<P, cached_index>;
template<typename P>
inline constexpr bool is_uncached_v = std::is_same_v<P, uncached_index>;

template<typename P>
inline constexpr bool is_padded_v = std::is_same_v<P, padded>;
template<typename P>
inline constexpr bool is_unpadded_v = std::is_same_v<P, unpadded>;

template<typename P>
inline constexpr bool is_cache_aligned_v = false;
template<std::size_t Align>
inline constexpr bool is_cache_aligned_v<cache_aligned<Align>> = true;

template<typename P>
inline constexpr std::size_t cache_alignment_v = 0;
template<std::size_t Align>
inline constexpr std::size_t cache_alignment_v<cache_aligned<Align>> = Align;

template<typename P>
inline constexpr bool is_acquire_release_v = std::is_same_v<P, acquire_release>;
template<typename P>
inline constexpr bool is_sequential_v = std::is_same_v<P, sequential_consistency>;

template<typename P>
inline constexpr bool is_batch_v = false;
template<std::size_t N>
inline constexpr bool is_batch_v<batch<N>> = true;

template<typename P>
inline constexpr std::size_t batch_size_v = 0;
template<std::size_t N>
inline constexpr std::size_t batch_size_v<batch<N>> = N;

template<typename P>
inline constexpr bool is_known_policy_v =
    is_capacity_v<P> || is_cached_v<P> || is_uncached_v<P> || is_padded_v<P>
    || is_unpadded_v<P> || is_cache_aligned_v<P> || is_acquire_release_v<P>
    || is_sequential_v<P> || is_batch_v<P>;

template<typename P>
inline constexpr bool is_index_policy_v = is_cached_v<P> || is_uncached_v<P>;
template<typename P>
inline constexpr bool is_layout_policy_v =
    is_padded_v<P> || is_unpadded_v<P> || is_cache_aligned_v<P>;
template<typename P>
inline constexpr bool is_order_policy_v = is_acquire_release_v<P> || is_sequential_v<P>;

template<typename... Policies>
struct policy_traits {
    static constexpr std::size_t unknown_count =
        (std::size_t{0} + ... + std::size_t{!is_known_policy_v<Policies>});
    static constexpr std::size_t capacity_count =
        (std::size_t{0} + ... + std::size_t{is_capacity_v<Policies>});
    static constexpr std::size_t index_count =
        (std::size_t{0} + ... + std::size_t{is_index_policy_v<Policies>});
    static constexpr std::size_t layout_count =
        (std::size_t{0} + ... + std::size_t{is_layout_policy_v<Policies>});
    static constexpr std::size_t alignment_count =
        (std::size_t{0} + ... + std::size_t{is_cache_aligned_v<Policies>});
    static constexpr std::size_t order_count =
        (std::size_t{0} + ... + std::size_t{is_order_policy_v<Policies>});
    static constexpr std::size_t batch_count =
        (std::size_t{0} + ... + std::size_t{is_batch_v<Policies>});

    static constexpr std::size_t capacity_sum =
        (std::size_t{0} + ... + capacity_storage_v<Policies>);
    static constexpr std::size_t alignment_sum =
        (std::size_t{0} + ... + cache_alignment_v<Policies>);
    static constexpr std::size_t batch_sum =
        (std::size_t{0} + ... + batch_size_v<Policies>);

    static constexpr bool wants_cached =
        (false || ... || is_cached_v<Policies>);
    static constexpr bool wants_padded =
        (false || ... || is_padded_v<Policies>)
        || (false || ... || is_cache_aligned_v<Policies>);
    static constexpr bool wants_unpadded =
        (false || ... || is_unpadded_v<Policies>);
    static constexpr bool wants_sequential =
        (false || ... || is_sequential_v<Policies>);

    static constexpr std::size_t storage =
        capacity_count == 0 ? default_storage_size : capacity_sum;
    static constexpr bool cached = wants_cached;
    static constexpr bool padded = wants_padded;
    static constexpr bool sequential = wants_sequential;
    static constexpr std::size_t alignment =
        alignment_count == 0 ? default_cache_alignment : alignment_sum;
    static constexpr std::size_t batch =
        batch_count == 0 ? default_batch_size : batch_sum;

    static constexpr bool alignment_is_power_of_two =
        alignment != 0 && (alignment & (alignment - 1)) == 0;
};

}  // namespace staticflow::detail
