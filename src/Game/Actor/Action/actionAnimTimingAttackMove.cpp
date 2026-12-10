// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimTimingAttackMove.h"

#include "Game/Actor/Action/actionCommon.h"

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

void AnimTimingAttackMove::leave_() {
    botw::abi::tail_call<void>(0x02c19c50u, detail::ptrOf(mActor), &mRigidBodyName_s);
}

BOTW_EXPORT(0x020cc4a4, &AnimTimingAttackMove::leave_);
BOTW_EXPORT(0x020cc4b4, &AnimTimingAttackMove::loadParams_);

BOTW_EXPORT(0x020cbbd0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020cbc24, &AnimTimingAttackMove::init_);
BOTW_EXPORT(0x020cbc2c, &AnimTimingAttackMove::enter_);
BOTW_EXPORT(0x020ccb50, &AnimTimingAttackMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
