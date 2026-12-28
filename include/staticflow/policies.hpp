#pragma once

#include <cstddef>

namespace staticflow {

// capacity<N> is the storage size, matching the N in the earlier queues.
// One slot stays reserved, so spsc_queue::capacity() returns N - 1.
// N must be at least 2.
template<std::size_t N>
struct capacity {
    static constexpr std::size_t storage = N;
};

// Remote-index policy. The default is uncached_index.
struct cached_index {};
struct uncached_index {};

// Layout policy. The default is unpadded.
// padded uses default_cache_alignment.
// cache_aligned<Align> selects padding and that alignment.
// unpadded conflicts with either padding policy.
struct padded {};
struct unpadded {};

template<std::size_t Align>
struct cache_aligned {
    static constexpr std::size_t alignment = Align;
};

// Memory-order policy. The default is acquire_release.
// These are the only two supported combinations. There is no policy for a
// relaxed publication or for mixing orders inside one queue.
struct acquire_release {};
struct sequential_consistency {};

// Default maximum size for explicit batch operations that do not take a
// runtime count. N must be at least 1. The default is 32.
template<std::size_t N>
struct batch {
    static constexpr std::size_t size = N;
};

}  // namespace staticflow
