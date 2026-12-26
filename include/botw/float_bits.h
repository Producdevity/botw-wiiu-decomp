#pragma once

#include <cstdint>
#include <cstring>
#include <type_traits>

// Conversions between the single precision values in memory and the double precision values in the
// floating point registers. lfs and stfs move the bits of a NaN unchanged, but a C++ conversion
// makes a signalling NaN quiet.
namespace botw {

inline double f32_bits_to_f64(uint32_t bits) {
    if ((bits & 0x7FFFFFFFu) > 0x7F800000u) {
        const uint64_t wide = (static_cast<uint64_t>(bits & 0x80000000u) << 32) |
                              0x7FF0000000000000ull |
                              (static_cast<uint64_t>(bits & 0x007FFFFFu) << 29);
        double value;
        std::memcpy(&value, &wide, sizeof(value));
        return value;
    }
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return static_cast<double>(value);
}

inline uint32_t f64_to_f32_bits(double value) {
    uint64_t wide;
    std::memcpy(&wide, &value, sizeof(wide));
    if ((wide & 0x7FFFFFFFFFFFFFFFull) > 0x7FF0000000000000ull) {
        return (static_cast<uint32_t>(wide >> 32) & 0x80000000u) | 0x7F800000u |
               (static_cast<uint32_t>(wide >> 29) & 0x007FFFFFu);
    }
    const float narrow = static_cast<float>(value);
    uint32_t bits;
    std::memcpy(&bits, &narrow, sizeof(bits));
    return bits;
}

/// Value of a floating point register that holds the number.
template <typename T> inline double to_fpr(T value) {
    if constexpr (std::is_same_v<T, float>) {
        uint32_t bits;
        std::memcpy(&bits, &value, sizeof(bits));
        return f32_bits_to_f64(bits);
    } else {
        return static_cast<double>(value);
    }
}

/// Number that a floating point register holds.
template <typename T> inline T from_fpr(double fpr) {
    if constexpr (std::is_same_v<T, float>) {
        const uint32_t bits = f64_to_f32_bits(fpr);
        float value;
        std::memcpy(&value, &bits, sizeof(value));
        return value;
    } else {
        return static_cast<T>(fpr);
    }
}

} // namespace botw
