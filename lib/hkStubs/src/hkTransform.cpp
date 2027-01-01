// Names follow Havok's conventions.
#include <cmath>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "math/seadPpcMath.h"

namespace {

using sead::ppc::madd;

/// Vectors are processed in pairs, so the unused fourth component is calculated as well.
struct hkVector4 {
    be<f32> v[4];
};
BOTW_CHECK_SIZE(hkVector4, 0x10);

struct hkQuaternion {
    be<f32> x;
    be<f32> y;
    be<f32> z;
    be<f32> w;
};

/// The columns of the matrix.
struct hkRotation {
    void set(const hkQuaternion* quaternion);

    hkVector4 mColumns[3];
};
BOTW_CHECK_SIZE(hkRotation, 0x30);

struct hkTransform {
    void setInverse(const hkTransform* transform);

    hkRotation mRotation;
    hkVector4 mTranslation;
};
BOTW_CHECK_SIZE(hkTransform, 0x40);

void hkRotation::set(const hkQuaternion* quaternion) {
    const f32 x = quaternion->x;
    const f32 y = quaternion->y;
    const f32 z = quaternion->z;
    const f32 w = quaternion->w;
    const f32 x2 = x + x;
    const f32 y2 = y + y;
    const f32 z2 = z + z;

    const f32 xx = x2 * x;
    const f32 xy = y2 * x;
    const f32 xz = z2 * x;
    const f32 xw = x2 * w;
    const f32 yy = y2 * y;
    const f32 yz = z2 * y;
    const f32 yw = y2 * w;
    const f32 zz = z2 * z;
    const f32 zw = z2 * w;
#if BOTW_GUEST_LAYOUT
    // A vector that is set to one at startup.
    const auto* ones = botw::guest_to_host<const hkVector4>(0x105bb120u);
    const f32 one = ones->v[0];
    const f32 one_y = ones->v[1];
#else
    const f32 one = 1.0f;
    const f32 one_y = 1.0f;
#endif

    const auto setColumn = [this](u32 column, f32 a, f32 b, f32 c) {
        mColumns[column].v[0] = a;
        mColumns[column].v[1] = b;
        mColumns[column].v[2] = c;
        mColumns[column].v[3] = 0.0f;
    };
    setColumn(0, one - (yy + zz), xy + zw, xz - yw);
    setColumn(1, xy - zw, one_y - (xx + zz), yz + xw);
    setColumn(2, xz + yw, yz - xw, one - (xx + yy));
}

/// The rotation has to be orthogonal.
void hkTransform::setInverse(const hkTransform* transform) {
    const hkRotation rotation = transform->mRotation;
    for (u32 row = 0; row < 3; ++row) {
        for (u32 column = 0; column < 3; ++column)
            mRotation.mColumns[row].v[column] = rotation.mColumns[column].v[row];
        mRotation.mColumns[row].v[3] = rotation.mColumns[2].v[row];
    }

    const f32 x = -transform->mTranslation.v[0];
    const f32 y = -transform->mTranslation.v[1];
    const f32 z = -transform->mTranslation.v[2];
    for (u32 i = 0; i < 4; ++i) {
        const hkVector4* columns = mRotation.mColumns;
        mTranslation.v[i] = madd(columns[2].v[i], z, madd(columns[1].v[i], y, columns[0].v[i] * x));
    }
}

struct hkAabb {
    hkVector4 mMin;
    hkVector4 mMax;
};
BOTW_CHECK_SIZE(hkAabb, 0x20);

/// Box with an offset.
struct hkpBoxShape {
    void getAabb(const hkTransform* transform, f32 tolerance, hkAabb* aabb) const;

    BOTW_PAD(0x00, 0x10);
    be<f32> mRadius;
    BOTW_PAD(0x14, 0x0c);
    hkVector4 mHalfExtents;
    hkVector4 mCenter;
};
BOTW_CHECK_OFFSET(hkpBoxShape, mHalfExtents, 0x20);
BOTW_CHECK_OFFSET(hkpBoxShape, mCenter, 0x30);

void hkpBoxShape::getAabb(const hkTransform* transform, f32 tolerance, hkAabb* aabb) const {
    const f32 radius = tolerance + mRadius;
    const hkVector4* columns = transform->mRotation.mColumns;
    f32 center[4];
    f32 extents[4];
    for (u32 i = 0; i < 4; ++i) {
        const auto term = [&](u32 axis) {
            return std::fabs(columns[axis].v[i] * mHalfExtents.v[axis]);
        };
        extents[i] = (term(0) + term(1)) + (term(2) + radius);
        center[i] = madd(columns[2].v[i], mCenter.v[2],
                         madd(columns[1].v[i], mCenter.v[1], columns[0].v[i] * mCenter.v[0])) +
                    transform->mTranslation.v[i];
    }
    for (u32 i = 0; i < 4; ++i) {
        aabb->mMax.v[i] = extents[i] + center[i];
        aabb->mMin.v[i] = -extents[i] + center[i];
    }
}

/// Convex hull whose vertices are stored in groups of four.
struct hkpConvexVerticesShape {
    struct FourVectors {
        hkVector4 mX;
        hkVector4 mY;
        hkVector4 mZ;
    };
    BOTW_CHECK_SIZE(FourVectors, 0x30);

    void getSupportingVertex(const hkVector4* direction, hkVector4* vertex) const;

    BOTW_PAD(0x00, 0x40);
    gptr<const FourVectors> mVertices;
    be<u32> mNumGroups;
};
BOTW_CHECK_OFFSET(hkpConvexVerticesShape, mVertices, 0x40);

/// Finds the vertex that is furthest in a direction. Its index is stored in the fourth component.
void hkpConvexVerticesShape::getSupportingVertex(const hkVector4* direction,
                                                 hkVector4* vertex) const {
    const FourVectors* groups = mVertices;
    const s32 num_vertices = static_cast<s32>(static_cast<u32>(mNumGroups) * 4u);
    u32 best_index = 0;
    f32 best[4];
    for (u32 i = 0; i < 4; ++i) {
#if BOTW_GUEST_LAYOUT
        // The smallest number.
        best[i] = botw::guest_to_host<const hkVector4>(0x105bb350u)->v[i];
#else
        best[i] = -3.402820018375656e+38f;
#endif
    }

    for (s32 first = 0; first < num_vertices; first += 4, ++groups) {
        f32 dots[4];
        u32 mask = 0;
        for (u32 i = 0; i < 4; ++i) {
            dots[i] = (groups->mX.v[i] * direction->v[0] + groups->mY.v[i] * direction->v[1]) +
                      groups->mZ.v[i] * direction->v[2];
            if (!(-(dots[i] - best[i]) >= 0.0f))
                mask |= 1u << i;
        }
        if (mask == 0)
            continue;

        u32 index;
        if (mask == 1 || mask == 2 || mask == 4 || mask == 8) {
            index = mask == 1 ? 0 : mask == 2 ? 1 : mask == 4 ? 2 : 3;
        } else {
            // The last one is preferred if several are equal.
            index = dots[0] > dots[1] ? 0 : 1;
            if (!(dots[index] > dots[2]))
                index = 2;
            if (!(dots[index] > dots[3]))
                index = 3;
        }
        best_index = static_cast<u32>(first) + index;
        for (f32& value : best)
            value = dots[index];
    }

    const FourVectors& group = static_cast<const FourVectors*>(mVertices)[best_index >> 2];
    const u32 lane = best_index & 3u;
    vertex->v[0] = group.mX.v[lane];
    vertex->v[1] = group.mY.v[lane];
    vertex->v[2] = group.mZ.v[lane];
    constexpr u32 cIntInRealTag = 0x3f000000; // Makes the index a valid float.
    *reinterpret_cast<be<u32>*>(&vertex->v[3]) = best_index | cIntInRealTag;
}

} // namespace

BOTW_EXPORT(0x03f988ac, &hkRotation::set);
BOTW_EXPORT(0x03f9f688, &hkTransform::setInverse);
BOTW_EXPORT(0x0402c690, &hkpConvexVerticesShape::getSupportingVertex);
BOTW_EXPORT(0x0402cd00, &hkpBoxShape::getAabb);
