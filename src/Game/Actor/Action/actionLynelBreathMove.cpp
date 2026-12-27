// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelBreathMove.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

f32 invSqrtStep(f32 x, f32 half, f32 three) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    return std::fmaf(-est_sq, x, three) * half_est;
}

bool checkPointWithinCone(const void* pt, f32 pos_x, f32 pos_y, f32 pos_z, f32 dir_x, f32 dir_y,
                          f32 dir_z, f32 thresh, f32 half, f32 three, f32 angle_limit) {
    f32 dx = detail::readField<f32>(pt, 0x0) - pos_x;
    f32 dy = detail::readField<f32>(pt, 0x4) - pos_y;
    f32 dz = detail::readField<f32>(pt, 0x8) - pos_z;
    const f32 sq_dist = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (sq_dist > thresh) {
        const f32 inv = invSqrtStep(sq_dist, half, three);
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }
    const f32 dot = std::fmaf(dir_z, dz, (dir_x * dx) + (dir_y * dy));
    const f64 cos_lim = botw::abi::call<f64>(0x04210d48u, angle_limit);
    return !(static_cast<f64>(dot) < cos_lim);
}

} // namespace

bool LynelBreathMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899e8u, 0x104899e4u, 0x1007ab94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007ab84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007ab74u>>(type);
}

bool LynelBreathMove::init_(sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_1 | 0x2000u)));
    return true;
}

bool LynelBreathMove::isFinished() const {
    f32 dir_x = detail::readField<f32>(this, 0x10);
    f32 dir_y = detail::readField<f32>(this, 0x14);
    f32 dir_z = detail::readField<f32>(this, 0x18);
    const f32 sq_len1 = std::fmaf(dir_z, dir_z, std::fmaf(dir_x, dir_x, dir_y * dir_y));
    const f32 thresh = detail::readGlobal<f32>(0x1007aba8u);
    const f32 half = detail::readGlobal<f32>(0x1007abb8u);
    const f32 three = detail::readGlobal<f32>(0x1007abbcu);

    f32 dist1 = sq_len1;
    if (sq_len1 > thresh) {
        const f32 inv = invSqrtStep(sq_len1, half, three);
        dir_x *= inv;
        dir_y *= inv;
        dir_z *= inv;
        dist1 = sq_len1 * inv;
    }

    void* actor = detail::ptrOf(mActor);
    const f32 pos_x = detail::readField<f32>(actor, 0x204);
    const f32 pos_y = detail::readField<f32>(actor, 0x214);
    const f32 pos_z = detail::readField<f32>(actor, 0x224);

    f32 vel_x = detail::readField<f32>(actor, 0x25c);
    f32 vel_y = detail::readField<f32>(actor, 0x260);
    f32 vel_z = detail::readField<f32>(actor, 0x264);
    const f32 sq_vel = std::fmaf(vel_z, vel_z, std::fmaf(vel_x, vel_x, vel_y * vel_y));
    const f32 angle_limit_pt = detail::readGlobal<f32>(0x1007abc0u);
    if (sq_vel > thresh) {
        const f32 inv_v = invSqrtStep(sq_vel, half, three);
        vel_x *= inv_v;
        vel_y *= inv_v;
        vel_z *= inv_v;
    }
    const f32 dot_vel = std::fmaf(dir_z, vel_z, (dir_x * vel_x) + (dir_y * vel_y));
    const f64 cos_vel = botw::abi::call<f64>(0x04210d48u, detail::readGlobal<f32>(0x1007abc4u));
    if (static_cast<f64>(dot_vel) < cos_vel)
        return true;

    if (botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) != 0u) {
        for (s32 i = 0; i < botw::abi::call<s32>(0x02c1b788u, actor); ++i) {
            const void* pt = botw::abi::call<const void*>(0x02c1b74cu, actor, i);
            if (pt != nullptr && checkPointWithinCone(pt, pos_x, pos_y, pos_z, dir_x, dir_y, dir_z,
                                                      thresh, half, three, angle_limit_pt)) {
                return true;
            }
        }
    }

    if (botw::abi::call<u32>(0x02c1b5c4u, actor, 0u) != 0u) {
        for (s32 i = 0; i < botw::abi::call<s32>(0x02c1b68cu, actor); ++i) {
            const void* pt = botw::abi::call<const void*>(0x02c1b650u, actor, i);
            if (pt != nullptr && checkPointWithinCone(pt, pos_x, pos_y, pos_z, dir_x, dir_y, dir_z,
                                                      thresh, half, three, angle_limit_pt)) {
                return true;
            }
        }
    }

    if (detail::readField<u8>(this, 0xc4) == 0u) {
        if (const void* sub = detail::vcallAt<const void*>(actor, 0xe8, 0x30c)) {
            if (detail::readField<u8>(sub, 0x88) != 2u)
                return true;
        }
    }

    const f32 scale_abc8 = detail::readGlobal<f32>(0x1007abc8u);
    if (botw::abi::call<u32>(0x02b46184u, detail::fieldPtr(this, 0x1c), dist1 * scale_abc8) != 0u)
        return true;

    return !(detail::readField<f32>(this, 0x94) > thresh);
}

BOTW_EXPORT(0x022ec034, &LynelBreathMove::init_);
BOTW_EXPORT(0x022ec1d0, &LynelBreathMove::isFinished);
BOTW_EXPORT(0x022ebfe0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ec874, &LynelBreathMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
