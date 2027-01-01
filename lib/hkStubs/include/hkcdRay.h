#pragma once

#include <cmath>
#include <limits>

#include "basis/seadTypes.h"
#include "botw/mem.h"
#include "math/seadPpcMath.h"

struct hkVector4 {
    be<f32> v[4];
};
BOTW_CHECK_SIZE(hkVector4, 0x10);

/// Ray for tests against bounding boxes. The fraction is zero at its origin.
struct hkcdRay {
    /// Directions that are almost parallel to a side of the boxes get a huge inverse.
    static f32 invertDirection(f32 direction) {
        constexpr f32 cMinDirection = std::numeric_limits<f32>::min();
        constexpr f32 cHugeValue = 3.402820018375656e+38f;
        return std::fabs(direction) - cMinDirection >= 0.0f ? sead::ppc::reciprocal(direction)
                                                            : cHugeValue;
    }
    /// Turns negative into positive zero.
    static f32 normalizeZero(f32 value) { return value == 0.0f ? 0.0f : value; }

    void setDirection(u32 axis, f32 value) {
        mInverse[axis] = invertDirection(normalizeZero(value));
    }

    /// Returns whether the ray enters a box before mMaxFraction, and where.
    template <typename Box> bool intersect(const Box& box, f32* entry) const {
        using sead::ppc::select;
        f32 near = 0.0f;
        f32 far = mMaxFraction;
        for (u32 axis = 0; axis < 3; ++axis) {
            const f32 a = (box.min(axis) - mOrigin[axis]) * mInverse[axis];
            const f32 b = (box.max(axis) - mOrigin[axis]) * mInverse[axis];
            const f32 first = a > b ? b : a;
            const f32 last = a > b ? a : b;
            near = axis == 0 ? select(first, first, near) : select(first - near, first, near);
            far = select(last - far, far, last);
        }
        *entry = near;
        return !(near > far);
    }

    f32 mOrigin[3];
    f32 mInverse[3];
    f32 mMaxFraction;
};
