// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimTimingAttackMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct AttackTargetView {
    BOTW_PAD(0x00, 0x258);
    be<u32> mTypeFlags;
};
BOTW_CHECK_OFFSET(AttackTargetView, mTypeFlags, 0x258);

} // namespace

void AnimTimingAttackMove::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mIsRound_s, "IsRound");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimTimingAttackMove::init_(sead::Heap* heap) { return true; }

void AnimTimingAttackMove::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 4, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mASName_s.mStringTop), 0u, 0u, 0u,
                          -1.0f);
    botw::abi::call<void>(0x02c19ac4u, detail::ptrOf(mActor), &mRigidBodyName_s, 0u);
    mFlag41 = 0;
    mFlag40 = 0;
    mFlag42 = 0;
    auto* target = detail::vcallAt<AttackTargetView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (target != nullptr) {
        const u8 is_non_player = (static_cast<u32>(target->mTypeFlags) & 0xffffu) != 23u ? 1 : 0;
        mFlag41 = is_non_player;
        mFlag42 = is_non_player;
    }
}

bool AnimTimingAttackMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487504u, 0x10487500u, 0x1001896cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001895cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001894cu>>(type);
}

void AnimTimingAttackMove::calc_() {
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr) {
        setFailed();
        return;
    }

    auto* target = detail::vcallAt<AttackTargetView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    void* actor = detail::ptrOf(mActor);
    if (target != nullptr) {
        mFlag41 = (static_cast<u32>(target->mTypeFlags) & 0xffffu) != 23u ? 1 : 0;
    }

    botw::GuestLocal<sead::SafeString> anim_name(detail::globalPtr<const char>(0x10263a00u));
    if (botw::abi::call<u32>(0x02953354u, actor, 0x2fu, anim_name.ptr(), 0u, 0u) != 0u) {
        const u8 flipped = static_cast<u8>(mFlag40) ^ 1u;
        mFlag40 = flipped;
        if (!detail::readBool(*detail::ptrOf(mIsRound_s)) || flipped != 0u) {
            botw::abi::call<void>(0x020cbce0u, this, 0.0f);
            detail::writeField<s32>(this, 0x3c, 1);
        } else {
            botw::abi::call<void>(0x020cbea4u, this, 0.0f);
            detail::writeField<s32>(this, 0x3c, 2);
        }
    } else if (botw::abi::call<u32>(0x02953444u, actor, 0x2fu, 0u, 0u, 0u) != 0u) {
        detail::writeField<s32>(this, 0x3c, 0);
    }

    const u32 evt =
        botw::abi::call<u32>(0x02953430u, detail::ptrOf(mActor), anim_name.ptr(), 0u, 0u);
    const f32 c_e8 = detail::readGlobal<f32>(0x100189e8u);
    if (evt != 0u) {
        botw::GuestLocal<sead::FixedSafeString<9>> fixed_str(0x100189acu);
        botw::abi::call<void>(0x0294ccf8u, fixed_str.ptr(), anim_name.ptr());
        if (void* mgr = botw::abi::call<void*>(0x02c199c0u, actor); mgr != nullptr) {
            s32 cnt = botw::abi::call<s32>(0x02b71800u, actor);
            if (cnt < 1)
                cnt = 1;
            const u32 str_id = botw::abi::call<u32>(0x02c1aa44u, fixed_str.ptr());
            botw::abi::call<void>(0x02c14f90u, mgr, 0x2000u, 0u, cnt, 0u, 0u, 1u, str_id, 0u, 1u,
                                  -1, c_e8);
            botw::abi::call<void>(0x02c19ee0u, actor, &mRigidBodyName_s, 0u);
        }
    } else if (botw::abi::call<u32>(0x02953484u, detail::ptrOf(mActor), 0u, 0u, 0u) != 0u) {
        botw::abi::call<void>(0x02c1a178u, actor, &mRigidBodyName_s, 0u);
    }

    const f32 c_fc = detail::readGlobal<f32>(0x100189fcu);
    if (mFlag42 != 0 && botw::abi::call<void*>(0x0344a464u, phys) != nullptr) {
        botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x30),
                              detail::readGlobal<f32>(0x10018a00u));
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x30));
        botw::GuestLocal<sead::Vector3f> vel;
        botw::abi::call<void>(0x0344a890u, phys, vel.ptr());
        f32 vx = static_cast<f32>(vel->x);
        f32 vy = static_cast<f32>(vel->y);
        f32 vz = static_cast<f32>(vel->z);
        const f32 xz_sq = std::fmaf(vx, vx, vz * vz);
        if (xz_sq > c_e8) {
            const f32 inv = detail::invSqrt(xz_sq);
            vx *= inv;
            vz *= inv;
        }
        const f32 speed = detail::readField<f32>(this, 0x30) * c_fc;
        const f32 clamped_y = (vy >= c_e8) ? c_e8 : vy;
        botw::GuestLocal<sead::Vector3f> out_vel;
        out_vel->x = vx * speed;
        out_vel->y = clamped_y;
        out_vel->z = vz * speed;
        botw::abi::call<void>(0x0344ae90u, phys, out_vel.ptr());
        botw::abi::call<void>(0x02b744a0u, phys, detail::readGlobal<f32>(0x10018a0cu));
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
            setFinished();
        return;
    }

    const s32 mode = detail::readField<s32>(this, 0x3c);
    if (mode == 0) {
        botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x30),
                              detail::readGlobal<f32>(0x10018a04u));
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x30));
        botw::abi::call<void>(0x03448b44u, phys, detail::readField<f32>(this, 0x30) * c_fc);
        botw::abi::call<void>(0x02b744a0u, phys, detail::readGlobal<f32>(0x10018a0cu));
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
            setFinished();
        return;
    }

    botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x30),
                          detail::readGlobal<f32>(0x10018a08u));
    botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x30));
    botw::abi::call<void>(0x03448b44u, phys, detail::readField<f32>(this, 0x30) * c_fc);

    void* cur_actor = detail::ptrOf(mActor);
    botw::GuestLocal<std::array<be<u32>, 3>> dir;
    if (mode == 2) {
        (*dir)[0] = std::bit_cast<u32>(-detail::readField<f32>(cur_actor, 0x200));
        (*dir)[1] = std::bit_cast<u32>(-detail::readField<f32>(cur_actor, 0x210));
        (*dir)[2] = std::bit_cast<u32>(-detail::readField<f32>(cur_actor, 0x220));
    } else {
        (*dir)[0] = detail::readField<u32>(cur_actor, 0x200);
        (*dir)[1] = detail::readField<u32>(cur_actor, 0x210);
        (*dir)[2] = detail::readField<u32>(cur_actor, 0x220);
    }
    botw::abi::call<void>(0x02b63230u, phys, dir.ptr());
    botw::abi::call<void>(0x02b744a0u, phys, detail::readGlobal<f32>(0x10018a0cu));
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
        setFinished();
}

void AnimTimingAttackMove::leave_() {
    botw::abi::tail_call<void>(0x02c19c50u, detail::ptrOf(mActor), &mRigidBodyName_s);
}

BOTW_EXPORT(0x020cc4a4, &AnimTimingAttackMove::leave_);
BOTW_EXPORT(0x020cc4b4, &AnimTimingAttackMove::loadParams_);

BOTW_EXPORT(0x020cbbd0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020cbc24, &AnimTimingAttackMove::init_);
BOTW_EXPORT(0x020cbc2c, &AnimTimingAttackMove::enter_);
BOTW_EXPORT(0x020cbeec, &AnimTimingAttackMove::calc_);
BOTW_EXPORT(0x020ccb50, &AnimTimingAttackMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
