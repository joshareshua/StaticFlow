#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace staticflow::bench {

template<std::size_t Bytes>
struct Payload {
    static_assert(Bytes >= 8, "payload must hold a sequence number");
    static_assert((Bytes & (Bytes - 1)) == 0, "payload size must be a power of two");

    unsigned char raw[Bytes];

    std::uint64_t seq() const noexcept {
        std::uint64_t value = 0;
        std::memcpy(&value, raw, sizeof(value));
        return value;
    }

    void fill(std::uint64_t value) noexcept {
        std::memcpy(raw, &value, sizeof(value));
        for (std::size_t i = 8; i < Bytes; ++i) {
            raw[i] = static_cast<unsigned char>(value + 131u * (i + 1u));
        }
    }

    bool valid(std::uint64_t expected) const noexcept {
        if (seq() != expected) {
            return false;
        }
        for (std::size_t i = 8; i < Bytes; ++i) {
            if (raw[i] != static_cast<unsigned char>(expected + 131u * (i + 1u))) {
                return false;
            }
        }
        return true;
    }
};

static_assert(sizeof(Payload<8>) == 8);
static_assert(sizeof(Payload<64>) == 64);
static_assert(sizeof(Payload<256>) == 256);
static_assert(sizeof(Payload<1024>) == 1024);

}  // namespace staticflow::bench
