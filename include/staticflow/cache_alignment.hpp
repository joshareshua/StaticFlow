#pragma once

#include <cstddef>
#include <new>

namespace staticflow {

// std::hardware_destructive_interference_size is an implementation constant.
// It is not a runtime measurement of the CPU this binary is running on.
// Apple libc++ currently defines it as 64. The Apple M1 reports
// hw.cachelinesize == 128, so a 64-byte separation can still leave two
// indices on one hardware cache line.
//
// default_cache_alignment is the library constant when that constant is at
// least the known platform line size. On Apple arm64 it is raised to 128
// when the library constant is smaller. Queues take the alignment as a
// template parameter, so a caller can override this default.

inline constexpr std::size_t library_destructive_interference_size =
#ifdef __cpp_lib_hardware_interference_size
    std::hardware_destructive_interference_size;
#else
    0;
#endif

inline constexpr std::size_t default_cache_alignment = [] {
    std::size_t align = 64;
#ifdef __cpp_lib_hardware_interference_size
    align = std::hardware_destructive_interference_size;
#endif
#if defined(__APPLE__) && (defined(__aarch64__) || defined(__arm64__))
    if (align < 128) {
        align = 128;
    }
#endif
    return align;
}();

}  // namespace staticflow
