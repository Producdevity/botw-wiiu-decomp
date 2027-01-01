#pragma once

#include <cmath>
#include <limits>

#include "basis/seadTypes.h"

/// Float operations with the exact results of the corresponding PowerPC instructions.
namespace sead::ppc {

/// a * b + c with a single rounding.
inline f32 madd(f32 a, f32 b, f32 c) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(b), static_cast<f64>(c)));
}

/// c - a * b with a single rounding.
inline f32 nmsub(f32 a, f32 b, f32 c) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(b), -static_cast<f64>(c)));
}

/// Single step of the Newton-Raphson method that compilers add to ps_res. The instruction itself is
/// only an estimate on the console, which is replaced by the rounded quotient here.
inline f32 reciprocal(f32 value) {
    const f32 estimate = static_cast<f32>(1.0 / static_cast<f64>(value));
    return madd(nmsub(estimate, value, 1.0f), estimate, estimate);
}

/// The second value is selected for negative numbers and NaN.
inline f32 select(f32 condition, f32 a, f32 b) { return condition >= 0.0f ? a : b; }

/// Rounds towards zero. Values that do not fit are clamped, and NaN gives the smallest integer.
inline s32 toInt(f32 value) {
    constexpr f32 cLimit = 2147483648.0f;
    if (value >= cLimit)
        return std::numeric_limits<s32>::max();
    if (!(value >= -cLimit))
        return std::numeric_limits<s32>::min();
    return static_cast<s32>(value);
}

/// The compiler splits the range of unsigned integers in two halves. NaN gives zero.
inline u32 toUnsigned(f32 value) {
    constexpr f32 cHalf = 2147483648.0f;
    if (value < cHalf)
        return static_cast<u32>(toInt(value));
    return static_cast<u32>(toInt(value - cHalf)) + 0x80000000u;
}

/// Shifts by 32 to 63 give zero, and higher bits of the count are ignored.
inline u32 shiftLeft(u32 value, u32 count) {
    return (count & 0x20u) != 0 ? 0 : value << (count & 0x1fu);
}

} // namespace sead::ppc
