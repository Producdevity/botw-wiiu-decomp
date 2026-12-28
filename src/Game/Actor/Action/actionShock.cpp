// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShock.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

f32 shockInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return -std::fmaf(est * est, x, -three) * (est * half);
}

f32 shockScaledInvSqrt(f32 x, f32 scale, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return -std::fmaf(est * est, x, -three) * ((est * half) * scale);
}

} // namespace

void Shock::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    if (phys == nullptr)
        return;

    botw::GuestLocal<sead::Vector3f> vel;
    detail::writeField<u32>(vel.ptr(), 0x0, detail::readField<u32>(actor, 0x25c));
    detail::writeField<u32>(vel.ptr(), 0x4, detail::readField<u32>(actor, 0x260));
    detail::writeField<u32>(vel.ptr(), 0x8, detail::readField<u32>(actor, 0x264));

    if (botw::abi::call<u32>(0x02c19940u, actor) != 0u) {
        void* hit = botw::abi::call<void*>(0x02c19904u, actor, 0u);
        const f32 force = detail::readField<f32>(detail::ptrOf(mHitImpactForce_s), 0x0);
        vel->x = static_cast<f32>(vel->x) + detail::readField<f32>(hit, 0x0c) * force;
        vel->y = static_cast<f32>(vel->y) + detail::readField<f32>(hit, 0x10) * force;
        vel->z = static_cast<f32>(vel->z) + detail::readField<f32>(hit, 0x14) * force;
    } else if (void* dmg = botw::abi::call<void*>(0x02b62bc8u, actor); dmg != nullptr) {
        botw::GuestLocal<sead::Vector3f> hit_dir;
        botw::abi::call<void>(0x0295a0bcu, hit_dir.ptr(), actor, dmg);
        const f32 force = detail::readField<f32>(detail::ptrOf(mHitImpactForce_s), 0x0);
        vel->x = static_cast<f32>(vel->x) + static_cast<f32>(hit_dir->x) * force;
        vel->y = static_cast<f32>(vel->y) + static_cast<f32>(hit_dir->y) * force;
        vel->z = static_cast<f32>(vel->z) + static_cast<f32>(hit_dir->z) * force;
    }

    botw::GuestLocal<sead::Vector3f> ground_nrm;
    botw::abi::call<void>(0x02b6659cu, ground_nrm.ptr(), actor);

    botw::GuestLocal<sead::Vector3f> axis;
    axis->x = -static_cast<f32>(ground_nrm->x);
    axis->y = -static_cast<f32>(ground_nrm->y);
    axis->z = -static_cast<f32>(ground_nrm->z);

    const u32 zero_bits = detail::readGlobal<u32>(0x1009d498u);
    const f32 zero = detail::readGlobal<f32>(0x1009d498u);
    const f32 half = detail::readGlobal<f32>(0x1009d49cu);
    const f32 three = detail::readGlobal<f32>(0x1009d4a0u);
    const f32 eps = detail::readGlobal<f32>(0x1009d4a4u);

    const f32 axis_sq = std::fmaf(static_cast<f32>(axis->z), static_cast<f32>(axis->z),
                                  std::fmaf(static_cast<f32>(axis->x), static_cast<f32>(axis->x),
                                            static_cast<f32>(axis->y) * static_cast<f32>(axis->y)));
    f32 axis_len = axis_sq;
    if (axis_sq > zero) {
        const f32 inv = shockInvSqrt(axis_sq, half, three);
        axis->x = static_cast<f32>(axis->x) * inv;
        axis->y = static_cast<f32>(axis->y) * inv;
        axis->z = static_cast<f32>(axis->z) * inv;
        axis_len = axis_sq * inv;
    }
    if (axis_len < eps) {
        detail::writeField<u32>(axis.ptr(), 0x0, detail::readGlobal<u32>(0x10549de8u));
        detail::writeField<u32>(axis.ptr(), 0x4, detail::readGlobal<u32>(0x10549decu));
        detail::writeField<u32>(axis.ptr(), 0x8, detail::readGlobal<u32>(0x10549df0u));
    }

    botw::GuestLocal<sead::Vector3f> axis_copy;
    detail::copyWords(axis_copy.ptr(), axis.ptr(), 3u);
    botw::abi::call<void>(0x037cfcc4u, vel.ptr(), vel.ptr(), axis_copy.ptr());

    botw::GuestLocal<sead::Vector3f> out_vel;
    detail::copyWords(out_vel.ptr(), vel.ptr(), 3u);
    const f32 out_sq =
        std::fmaf(static_cast<f32>(out_vel->z), static_cast<f32>(out_vel->z),
                  std::fmaf(static_cast<f32>(out_vel->x), static_cast<f32>(out_vel->x),
                            static_cast<f32>(out_vel->y) * static_cast<f32>(out_vel->y)));
    if (out_sq > zero) {
        const f32 inv = shockInvSqrt(out_sq, half, three);
        out_vel->x = static_cast<f32>(out_vel->x) * inv;
        out_vel->y = static_cast<f32>(out_vel->y) * inv;
        out_vel->z = static_cast<f32>(out_vel->z) * inv;
    }
    botw::abi::call<void>(0x02b63230u, phys, out_vel.ptr());

    if (detail::vcallAt<u32>(this, 0x0c, 0x104) != 0u) {
        const f32 neg_eps = detail::readGlobal<f32>(0x1009d4a8u);
        const f32 drop_xz = detail::readField<f32>(detail::ptrOf(mWeaponDropSpeedXZ_s), 0x0);
        botw::GuestLocal<sead::Vector3f> drop_vel;
        if (neg_eps > drop_xz || drop_xz > eps) {
            const f32 neg_x = -detail::readField<f32>(actor, 0x200);
            const f32 neg_z = -detail::readField<f32>(actor, 0x220);
            drop_vel->x = neg_x;
            detail::writeField<u32>(drop_vel.ptr(), 0x4, zero_bits);
            drop_vel->z = neg_z;
            const f32 xz_sq = std::fmaf(neg_x, neg_x, neg_z * neg_z);
            if (xz_sq > zero) {
                const f32 scale = shockScaledInvSqrt(xz_sq, drop_xz, half, three);
                drop_vel->x = neg_x * scale;
                drop_vel->y = zero * scale;
                drop_vel->z = neg_z * scale;
            }
        } else {
            detail::writeField<u32>(drop_vel.ptr(), 0x0, zero_bits);
            detail::writeField<u32>(drop_vel.ptr(), 0x8, zero_bits);
        }
        detail::writeField<u32>(drop_vel.ptr(), 0x4,
                                detail::readField<u32>(detail::ptrOf(mWeaponDropSpeedY_s), 0x0));
        detail::vcallAt<void>(this, 0x0c, 0x10c, drop_vel.ptr());
    }

    mASName_s.callAssureTermination();
    const u32 as_val_bits = detail::readGlobal<u32>(0x1009d4acu);
    const f32 as_val_f = detail::readGlobal<f32>(0x1009d4acu);
    botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 0u,
                          detail::readField<s32>(detail::ptrOf(mASSlot_s), 0x0), 0u, as_val_f);

    const f32 kb_time = static_cast<f32>(
        static_cast<f64>(detail::readField<s32>(detail::ptrOf(mKnockBackTime_s), 0x0)));
    mFlags.set(Flag_Changeable);
    mKnockBackTimer = kb_time;
    mTimer38 = kb_time;
    detail::writeField<u32>(this, 0x3c, as_val_bits);
}

void Shock::loadParams_() {
    getStaticParam(&mHitImpactForce_s, "HitImpactForce");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mKnockBackTime_s, "KnockBackTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mWeaponDropSpeedXZ_s, "WeaponDropSpeedXZ");
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mASSlot_s, "ASSlot");
}

bool Shock::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5d0u, 0x1048a5ccu, 0x1009d448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009d438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009d428u>>(type);
}

BOTW_EXPORT(0x023ad478, &Shock::enter_);
BOTW_EXPORT(0x023ada48, &Shock::loadParams_);
BOTW_EXPORT(0x023adf40, &Shock::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023ae054, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
