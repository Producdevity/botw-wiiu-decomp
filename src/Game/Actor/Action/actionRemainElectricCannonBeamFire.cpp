// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainElectricCannonBeamFire.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

void RemainElectricCannonBeamFire::calc_() {
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x24),
                          detail::readGlobal<f32>(0x10092630u));
    const f32 zero = detail::readGlobal<f32>(0x10092610u);
    if (detail::readField<f32>(this, 0x24) > zero)
        return;

    const s32 count = detail::readField<s32>(this, 0x2c);
    if (count >= 4)
        return;

    f32 max_dist = zero;
    if (void* mgr = detail::readGlobalPtr(0x1046d6d8u)) {
        if (void* sub = detail::readPtr(mgr, 0x14)) {
            max_dist = detail::readField<f32>(sub, 0x41c);
        }
    }

    const f32 count_f = static_cast<f32>(count);
    const f32 angle =
        (count_f * detail::readGlobal<f32>(0x10092640u)) * detail::readGlobal<f32>(0x10092644u);
    const f32 radius = max_dist * detail::readGlobal<f32>(0x10092648u);

    botw::GuestLocal<sead::Vector3f> offset_pos(sead::Vector3f::zero());
    botw::abi::call<void>(0x037ce344u, angle, radius, offset_pos.ptr());

    const auto* target_pos = detail::ptrOf(mTargetPos_d);
    offset_pos->x = static_cast<f32>(offset_pos->x) + static_cast<f32>(target_pos->x);
    offset_pos->z = static_cast<f32>(offset_pos->z) + static_cast<f32>(target_pos->z);

    const sead::Vector3f safe_pos = *detail::ptrOf(mSafePos_d);
    const f32 dx2d = static_cast<f32>(offset_pos->x) - static_cast<f32>(safe_pos.x);
    const f32 dz2d = static_cast<f32>(offset_pos->z) - static_cast<f32>(safe_pos.z);
    const f32 dist_sq = std::fmaf(dx2d, dx2d, dz2d * dz2d);
    const f32 inv_dist = dist_sq > zero ? detail::invSqrt(dist_sq) : zero;
    if (!(inv_dist * dist_sq > max_dist)) {
        const f32 zero_y = detail::readGlobal<f32>(0x10549dd4u);
        f32 dx = static_cast<f32>(offset_pos->x) - static_cast<f32>(safe_pos.x);
        f32 dy = zero_y;
        f32 dz = static_cast<f32>(offset_pos->z) - static_cast<f32>(safe_pos.z);
        const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (len_sq > zero) {
            const f32 inv_len = detail::invSqrt(len_sq);
            dx = (dx * inv_len) * max_dist;
            dy = (dy * inv_len) * max_dist;
            dz = (dz * inv_len) * max_dist;
        } else {
            dx *= max_dist;
            dy *= max_dist;
            dz *= max_dist;
        }
        offset_pos->x = static_cast<f32>(offset_pos->x) + dx;
        offset_pos->y = static_cast<f32>(offset_pos->y) + dy;
        offset_pos->z = static_cast<f32>(offset_pos->z) + dz;
    }

    botw::GuestLocal<detail::LocalStorage<0x98u>> raycast{};
    botw::GuestLocal<be<u32>> layer(15u);
    botw::abi::call<void>(0x034cc1f8u, raycast.ptr(), 0u, layer.ptr());
    botw::abi::call<void>(0x033a5600u, raycast.ptr());

    const auto* av = actor::actorView(mActor);
    botw::GuestLocal<sead::Vector3f> ray_start;
    ray_start->x = offset_pos->x;
    ray_start->y = av->mMtx[1][3];
    ray_start->z = offset_pos->z;

    botw::GuestLocal<sead::Vector3f> ray_end;
    ray_end->x = offset_pos->x;
    ray_end->y = zero;
    ray_end->z = offset_pos->z;

    botw::abi::call<void>(0x034c9df4u, raycast.ptr(), ray_start.ptr(), ray_end.ptr());
    if (botw::abi::call<s32>(0x034cc2ccu, raycast.ptr(), 0u) == 0) {
        detail::writeField<u32>(offset_pos.ptr(), 0x4, detail::readField<u32>(target_pos, 0x4));
    } else {
        botw::GuestLocal<sead::Vector3f> hit_pos(sead::Vector3f::zero());
        botw::abi::call<void>(0x034c9f68u, raycast.ptr(), hit_pos.ptr());
        detail::writeField<u32>(offset_pos.ptr(), 0x4, detail::readField<u32>(hit_pos.ptr(), 0x4));
    }

    botw::abi::call<void>(0x02372e74u, this, offset_pos.ptr(), 1u);
    const s32 next_count = count + 1;
    detail::writeField<s32>(this, 0x2c, next_count);
    if (next_count == 4) {
        setFinished();
    } else {
        detail::writeField<u32>(this, 0x24, detail::readGlobal<u32>(0x1009262cu));
    }
    botw::abi::call<void>(0x034cc278u, raycast.ptr(), 2u);
}

bool RemainElectricCannonBeamFire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a21cu, 0x1048a218u, 0x100925b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100925a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092594u>>(type);
}

bool RemainElectricCannonBeamFire::init_(sead::Heap* heap) { return true; }

void RemainElectricCannonBeamFire::loadParams_() {
    getStaticParam(&mAtkDamage_s, "AtkDamage");
    getStaticParam(&mMinDamage_s, "MinDamage");
    getDynamicParam(&mIsProtected_d, "IsProtected");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mSafePos_d, "SafePos");
}

void RemainElectricCannonBeamFire::leave_() { botw::abi::tail_call<void>(0x023739a4u, this); }

BOTW_EXPORT(0x023735cc, &RemainElectricCannonBeamFire::calc_);
BOTW_EXPORT(0x023739ec, &RemainElectricCannonBeamFire::leave_);
BOTW_EXPORT(0x02374268, &RemainElectricCannonBeamFire::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02372bc4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02372c18, &RemainElectricCannonBeamFire::init_);
BOTW_EXPORT(0x023739f0, &RemainElectricCannonBeamFire::loadParams_);

} // namespace uking::action
