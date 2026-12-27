#pragma once

#include <cstddef>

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
