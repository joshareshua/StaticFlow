#pragma once

#include <chrono>
#include <cstdint>

namespace staticflow::bench {

using clock = std::chrono::steady_clock;

inline std::uint64_t now_ns() noexcept {
    return static_cast<std::uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(
            clock::now().time_since_epoch()).count());
}

inline double measure_clock_overhead_ns(int samples = 200000) {
    std::uint64_t sink = 0;
    const auto start = clock::now();
    for (int i = 0; i < samples; ++i) {
        sink += now_ns();
    }
    const auto end = clock::now();
    volatile std::uint64_t keep = sink;
    (void)keep;
    const auto total = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
    return static_cast<double>(total) / static_cast<double>(samples);
}

}  // namespace staticflow::bench
