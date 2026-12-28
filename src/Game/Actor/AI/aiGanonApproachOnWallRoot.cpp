// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonApproachOnWallRoot.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

f32 invSqrt(f32 value, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(value)));
    return std::fmaf(-est * est, value, three) * (est * half);
}

} // namespace

bool GanonApproachOnWallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0b0u, 0x1048c0acu, 0x100fb880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fb870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fb860u>>(type);
}

bool GanonApproachOnWallRoot::init_(sead::Heap* heap) { return true; }

void GanonApproachOnWallRoot::calc_() {
    botw::GuestLocal<std::array<u8, 0x24>> state_info{};
    botw::abi::call<void>(0x0262f9b8u, this, state_info.ptr());
    botw::abi::call<void>(0x037924b4u, &mTimer48);

    botw::GuestLocal<sead::Vector3f> target_pos_local;
    botw::abi::call<void>(0x0262fc04u, this, target_pos_local.ptr(), state_info.ptr());

    botw::GuestLocal<sead::Vector3f> wall_dir_local;
    botw::abi::call<void>(0x0262fbf4u, this, wall_dir_local.ptr());

    botw::GuestLocal<sead::Vector3f> actor_pos_unused;
    botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), actor_pos_unused.ptr());

    if (botw::abi::call<u32>(0x02630328u, this, state_info.ptr()) != 0u ||
        !(static_cast<f32>(mTimer48) > detail::readGlobal<f32>(0x100fb8e4u))) {
        setFinished();
    }

    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x02630f4cu;

    {
        botw::GuestLocal<sead::SafeString> key_dir(sead::SafeString::fromGuestAddr(0x100fb8f8u));
        vcallGetCurrentChild()->setDynamicParamImpl<0x0263129cu>(wall_dir_local.ptr(),
                                                                 key_dir.ptr(), setter.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_pos(sead::SafeString::fromGuestAddr(0x100fb8f0u));
        vcallGetCurrentChild()->setDynamicParamImpl<0x0263129cu>(target_pos_local.ptr(),
                                                                 key_pos.ptr(), setter.ptr());
    }

    if (!detail::readBool(*detail::ptrOf(mIsInterpolateYUp_s)))
        return;

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!phys) {
        setFailed();
        return;
    }

    void* actor = detail::ptrOf(mActor);
    const auto* target_pos = detail::ptrOf(mTargetPos_d);
    const u32 ax_bits = detail::readField<u32>(actor, 0x204);
    const u32 ay_bits = detail::readField<u32>(actor, 0x214);
    const u32 az_bits = detail::readField<u32>(actor, 0x224);
    const volatile u32* target_words = reinterpret_cast<const volatile u32*>(target_pos);
    (void)target_words[0];
    (void)target_words[1];
    (void)target_words[2];

    botw::GuestLocal<sead::Vector3f> desired_dir;
    detail::writeField<u32>(desired_dir.ptr(), 0x0, ax_bits);
    detail::writeField<u32>(desired_dir.ptr(), 0x4, ay_bits);
    detail::writeField<u32>(desired_dir.ptr(), 0x8, az_bits);
    botw::abi::call<void>(0x024769e4u, desired_dir.ptr(), actor,
                          detail::readGlobal<f32>(0x100fb894u));

    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 table_offset = static_cast<s32>(0xc0u + (slot < 3u ? slot * 4u : 0u));
    const void* dt_ptr = detail::readPtr(world_mgr, table_offset);
    const f32 step = detail::readGlobal<f32>(0x100fb8e8u) * detail::readField<f32>(dt_ptr, 0);
    botw::abi::call<void>(0x020077e4u, &mDir3c, desired_dir.ptr(), step);

    const f32 dx = static_cast<f32>(mDir3c.x);
    const f32 dy = static_cast<f32>(mDir3c.y);
    const f32 dz = static_cast<f32>(mDir3c.z);
    const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (len_sq > detail::readGlobal<f32>(0x100fb890u)) {
        const f32 half = detail::readGlobal<f32>(0x100fb85cu);
        const f32 three = detail::readGlobal<f32>(0x100fb89cu);
        const f32 inv = invSqrt(len_sq, half, three);
        mDir3c.z = dz * inv;
        mDir3c.x = dx * inv;
        mDir3c.y = dy * inv;
    }

    botw::abi::call<void>(0x0344a2d0u, phys, &mDir3c);

    const f32 scale = detail::readGlobal<f32>(0x100fb8ecu);
    botw::GuestLocal<sead::Vector3f> scaled_dir;
    scaled_dir->x = static_cast<f32>(mDir3c.x) * scale;
    scaled_dir->y = static_cast<f32>(mDir3c.y) * scale;
    scaled_dir->z = static_cast<f32>(mDir3c.z) * scale;
    botw::abi::call<void>(0x0344a2fcu, phys, scaled_dir.ptr());
}

void GanonApproachOnWallRoot::leave_() {}

void GanonApproachOnWallRoot::loadParams_() {
    getStaticParam(&mApproachTime_s, "ApproachTime");
    getStaticParam(&mMinDist_s, "MinDist");
    getStaticParam(&mMaxDist_s, "MaxDist");
    getStaticParam(&mFinDist_s, "FinDist");
    getStaticParam(&mIsInterpolateYUp_s, "IsInterpolateYUp");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02631430, &GanonApproachOnWallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0262f95c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0262f9b0, &GanonApproachOnWallRoot::init_);
BOTW_EXPORT(0x02630664, &GanonApproachOnWallRoot::calc_);
BOTW_EXPORT(0x02630ab8, &GanonApproachOnWallRoot::leave_);
BOTW_EXPORT(0x02630abc, &GanonApproachOnWallRoot::loadParams_);

} // namespace uking::ai
