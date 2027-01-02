#include "botw/abi.h"
#include "botw/globals.h"
#include "math/seadVector.h"

#include <array>
#include <cmath>
#include <limits>

namespace uking::player {
namespace {

struct AngleIndices {
    be<u32> x;
    be<u32> y;
    be<u32> z;
};
BOTW_CHECK_SIZE(AngleIndices, 0xc);

struct RotationMatrix {
    be<f32> m[3][3];
};
BOTW_CHECK_SIZE(RotationMatrix, 0x24);

struct PlayerTransform {
    be<f32> m[3][4];

    void setRotationAndPosition(const AngleIndices* angles, const sead::Vector3f* position);
};
BOTW_CHECK_SIZE(PlayerTransform, 0x30);

struct TrigSample {
    be<f32> sine;
    be<f32> sineDelta;
    be<f32> cosine;
    be<f32> cosineDelta;
};
BOTW_CHECK_SIZE(TrigSample, 0x10);

struct SinCos {
    f32 sine;
    f32 cosine;
};

SinCos lookupSinCos(u32 angle) {
    using Table = std::array<TrigSample, 256>;
    const auto& sample = botw::global_at<Table, 0x10261368>()[angle >> 24];
    const f32 t = static_cast<f32>(angle & 0x00ffffff) * botw::global_at<be<f32>, 0x101e4cb8>();
    return {std::fma(static_cast<f32>(sample.sineDelta), t, static_cast<f32>(sample.sine)),
            std::fma(static_cast<f32>(sample.cosineDelta), t, static_cast<f32>(sample.cosine))};
}

void PlayerTransform::setRotationAndPosition(const AngleIndices* angles,
                                             const sead::Vector3f* position) {
    const auto [sx, cx] = lookupSinCos(angles->x);
    const auto [sy, cy] = lookupSinCos(angles->y);
    const auto [sz, cz] = lookupSinCos(angles->z);
    m[1][0] = cy * sz;
    m[0][0] = cy * cz;
    m[2][0] = -sy;
    m[0][1] = std::fma(sx * sy, cz, -(cx * sz));
    m[1][1] = std::fma(sx * sy, sz, cx * cz);
    m[2][1] = sx * cy;
    m[0][2] = std::fma(cx * cz, sy, sx * sz);
    m[1][2] = std::fma(cx * sz, sy, -(sx * cz));
    m[2][2] = cx * cy;
    m[0][3] = position->x;
    m[1][3] = position->y;
    m[2][3] = position->z;
}

f32 inverseLength(f32 squared) {
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(squared));
    const auto half = static_cast<f32>(estimate * 0.5);
    const auto square = static_cast<f32>(estimate * estimate);
    return -std::fma(square, squared, -3.0f) * half;
}

u32 yawIndex(f32 x, f32 z) {
    const auto atanIndex = [](f32 ratio) { return botw::abi::call<u32>(0x030ab9a0, ratio); };
    if (z == 0.0f && x == 0.0f)
        return 0;
    if (z < 0.0f) {
        if (x < 0.0f) {
            if (z > x)
                return 0xc0000000u - atanIndex(z / x);
            return 0x80000000u + atanIndex(x / z);
        }
        if (-z < x)
            return 0x40000000u + atanIndex(-(z / x));
        return 0x80000000u - atanIndex(-(x / z));
    }
    if (x < 0.0f) {
        if (z < -x)
            return 0xc0000000u + atanIndex(-(z / x));
        return 0u - atanIndex(-(x / z));
    }
    if (z < x)
        return 0x40000000u - atanIndex(z / x);
    return atanIndex(x / z);
}

u32 toUnsigned(f32 value) {
    constexpr f32 bias = 0x1p31f;
    const bool biased = !(value < bias);
    if (biased)
        value -= bias;
    s32 truncated = std::numeric_limits<s32>::min();
    if (value >= bias)
        truncated = std::numeric_limits<s32>::max();
    else if (value > -bias)
        truncated = static_cast<s32>(value);
    return static_cast<u32>(truncated) + (biased ? 0x80000000u : 0u);
}

struct PlayerOrientation {
    BOTW_PAD(0x0, 0x1568);
    PlayerTransform transform;
    BOTW_PAD(0x1598, 0x1b18 - 0x1598);
    be<f32> rotationScale;

    sead::Vector3f axis(u32 column) const {
        const f32 x = transform.m[0][column];
        const f32 y = transform.m[1][column];
        const f32 z = transform.m[2][column];
        const f32 squared = std::fma(z, z, std::fma(x, x, y * y));
        if (squared > 0.0f) {
            const f32 inverse = inverseLength(squared);
            return {x * inverse, y * inverse, z * inverse};
        }
        return {x, y, z};
    }

    void getYawIndex(be<u32>* output) const {
        auto forward = axis(2);
        const f32 x = forward.x;
        const f32 z = forward.z;
        const f32 squared = std::fma(x, x, z * z);
        const f32 inverse = squared > 0.0f ? inverseLength(squared) : 0.0f;
        if (inverse * squared == 0.0f)
            forward = axis(1);
        const u32 angle = yawIndex(forward.x, forward.z);
        if (!output)
            output = botw::abi::call<be<u32>*>(0x0308e578, 4u);
        if (output)
            *output = angle;
    }

    f32 getYaw() const {
        const auto forward = axis(2);
        return botw::abi::call<f32>(0x04210e90, static_cast<f32>(forward.x),
                                    static_cast<f32>(forward.z));
    }

    void applyRotation(const RotationMatrix& rotation, bool preservePosition) {
        botw::GuestLocal<PlayerTransform> result;
        for (u32 row = 0; row < 3; ++row) {
            const f32 x = rotation.m[row][0];
            const f32 y = rotation.m[row][1];
            const f32 z = rotation.m[row][2];
            for (u32 column = 0; column < 4; ++column) {
                if (preservePosition && column == 3) {
                    result->m[row][column] = transform.m[row][column];
                    continue;
                }
                const f32 xy = std::fma(static_cast<f32>(transform.m[1][column]), y,
                                        transform.m[0][column] * x);
                result->m[row][column] = std::fma(static_cast<f32>(transform.m[2][column]), z, xy);
            }
        }
        botw::abi::call<void>(0x03c6fe5c, result.ptr(), &transform);
    }

    void rotate(const RotationMatrix* rotation) { applyRotation(*rotation, false); }

    void setYawIndex(const be<u32>* target) {
        botw::GuestLocal<be<u32>> current;
        getYawIndex(current.ptr());
        const u32 delta = (*target - *current) & botw::global_at<be<u32>, 0x1031c9f4>();
        botw::GuestLocal<RotationMatrix> rotation;
        botw::abi::call<void>(0x02650b90, rotation.ptr(), 0u, delta, 0u);
        applyRotation(*rotation, true);
    }

    void rotateIndices(const AngleIndices* angles) {
        const u32 scale = toUnsigned(rotationScale);
        botw::GuestLocal<RotationMatrix> rotation;
        botw::abi::call<void>(0x02650b90, rotation.ptr(), angles->x * scale, angles->y * scale,
                              angles->z * scale);
        applyRotation(*rotation, false);
    }

    void rotateAngles(const sead::Vector3f* angles) {
        botw::GuestLocal<sead::Vector3f> scaled;
        scaled->x = angles->x * rotationScale;
        scaled->y = angles->y * rotationScale;
        scaled->z = angles->z * rotationScale;
        botw::GuestLocal<RotationMatrix> rotation;
        botw::abi::call<void>(0x020344ec, rotation.ptr(), scaled.ptr());
        applyRotation(*rotation, false);
    }

    void rotateYawIndex(const be<u32>* angle) {
        const AngleIndices angles{0, *angle, 0};
        rotateIndices(&angles);
    }

    void rotateYaw(f32 angle) {
        const sead::Vector3f angles{0.0f, angle, 0.0f};
        rotateAngles(&angles);
    }

    void setYaw(f32 target) {
        botw::GuestLocal<sead::Vector3f> delta;
        delta->y = target - getYaw();
        botw::GuestLocal<RotationMatrix> rotation;
        botw::abi::call<void>(0x020344ec, rotation.ptr(), delta.ptr());
        applyRotation(*rotation, false);
    }
};
BOTW_CHECK_SIZE(PlayerOrientation, 0x1b1c);
BOTW_CHECK_OFFSET(PlayerOrientation, transform, 0x1568);
BOTW_CHECK_OFFSET(PlayerOrientation, rotationScale, 0x1b18);

BOTW_EXPORT(0x02d5a5d8, &PlayerOrientation::getYawIndex);
BOTW_EXPORT(0x02d66930, &PlayerOrientation::setYawIndex);
BOTW_EXPORT(0x02d68074, &PlayerOrientation::getYaw);
BOTW_EXPORT(0x02d68104, &PlayerOrientation::rotate);
BOTW_EXPORT(0x02d681f0, &PlayerOrientation::rotateIndices);
BOTW_EXPORT(0x02d683f4, &PlayerOrientation::rotateAngles);
BOTW_EXPORT(0x02d6852c, &PlayerOrientation::rotateYawIndex);
BOTW_EXPORT(0x02d68564, &PlayerOrientation::rotateYaw);
BOTW_EXPORT(0x02d6859c, &PlayerOrientation::setYaw);
BOTW_EXPORT(0x02d7a680, &PlayerTransform::setRotationAndPosition);
} // namespace
} // namespace uking::player
