// Names follow Havok's conventions.
#pragma once

#include "basis/seadTypes.h"
#include "hkcdRay.h"

struct hkQuaternion {
    be<f32> x;
    be<f32> y;
    be<f32> z;
    be<f32> w;
};
BOTW_CHECK_SIZE(hkQuaternion, 0x10);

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

struct hkQsTransform {
    /// The scale is ignored.
    void copyToTransform(hkTransform* transform) const;

    hkVector4 mTranslation;
    hkQuaternion mRotation;
    hkVector4 mScale;
};
BOTW_CHECK_SIZE(hkQsTransform, 0x30);
