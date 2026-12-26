// Verified against Wii U v208.
#pragma once

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "basis/seadTypes.h"
#include "math/seadVector.h"

namespace uking::action::detail {

// Matches Espresso PPC frsqrte + one Newton-Raphson refinement step.
inline f32 invSqrt(f32 x) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * 0.5);
    const f32 corr =
        static_cast<f32>(-std::fma(static_cast<f64>(est_sq), static_cast<f64>(x), -3.0));
    return corr * half_est;
}

// b - a * c like the CPU's fnmsubs, which negates last: a result of zero is negative.
inline f32 nmsub(f32 a, f32 c, f32 b) { return -std::fmaf(a, c, -b); }

inline f32 rsqrtFast(f32 x) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 half_est = est * 0.5f;
    const f32 sq = est * est;
    const f32 nr = nmsub(sq, x, 3.0f);
    return nr * half_est;
}

/// Dot product of two vectors, rounded like the game's inlined version.
inline f32 dotProduct(const void* a, const void* b) {
    const f32 x = readField<f32>(a, 0x0) * readField<f32>(b, 0x0);
    const f32 y = readField<f32>(a, 0x4) * readField<f32>(b, 0x4);
    return std::fma(readField<f32>(a, 0x8), readField<f32>(b, 0x8), x + y);
}

/// Length of the current frame as seen by one of the CPU's cores.
inline f32 getWorldDelta(u32 core_id) {
    void* world_mgr = readGlobalPtr(0x1047c258u);
    const u32 slot = readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    void* frame_ptr = readPtr(world_mgr, offset);
    return readField<f32>(frame_ptr, 0);
}

inline f32 getWorldDelta() { return getWorldDelta(botw::abi::call<u32>(0x04005070u)); }

inline void rotateVecByQuat(sead::Vector3f& v, f32 qx, f32 qy, f32 qz, f32 qw) {
    const f32 vx = static_cast<f32>(v.x);
    const f32 vy = static_cast<f32>(v.y);
    const f32 vz = static_cast<f32>(v.z);

    const f32 tx = std::fmaf(qw, vx, std::fmaf(qy, vz, -(qz * vy)));
    const f32 ty = std::fmaf(qw, vy, std::fmaf(qz, vx, -(qx * vz)));
    const f32 tz = std::fmaf(qw, vz, std::fmaf(qx, vy, -(qy * vx)));
    const f32 tw_xy = nmsub(qy, vy, -(qx * vx));
    const f32 tw = nmsub(qz, vz, tw_xy);

    const f32 ox_0 = std::fmaf(tx, qw, -(ty * qz));
    const f32 ox_1 = std::fmaf(tz, qy, ox_0);
    const f32 ox = nmsub(tw, qx, ox_1);

    const f32 oy_0 = std::fmaf(tx, qz, ty * qw);
    const f32 oy_1 = nmsub(tz, qx, oy_0);
    const f32 oy = nmsub(tw, qy, oy_1);

    const f32 oz_0 = std::fmaf(ty, qx, -(tx * qy));
    const f32 oz_1 = std::fmaf(tz, qw, oz_0);
    const f32 oz = nmsub(tw, qz, oz_1);

    v.x = ox;
    v.y = oy;
    v.z = oz;
}

} // namespace uking::action::detail
