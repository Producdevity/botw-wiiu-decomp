// Verified against Wii U v208.
#pragma once

#include <cmath>

#include "Game/Actor/Action/actionMath.h"
#include "basis/seadTypes.h"
#include "math/seadVector.h"

namespace uking::action::detail {

/// Scales the vector to length 1 and returns the length it had.
inline f32 normalize(sead::Vector3f& v) {
    const f32 x = v.x;
    const f32 y = v.y;
    const f32 z = v.z;
    const f32 sq_length = std::fma(z, z, std::fma(x, x, y * y));
    if (!(sq_length > 0.0f))
        return sq_length;
    const f32 inv_length = invSqrt(sq_length);
    v.x = x * inv_length;
    v.y = y * inv_length;
    v.z = z * inv_length;
    return sq_length * inv_length;
}

/// Limits a value to the range from 0 to 1.
inline f32 clampUnit(f32 x) { return x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x; }

} // namespace uking::action::detail
