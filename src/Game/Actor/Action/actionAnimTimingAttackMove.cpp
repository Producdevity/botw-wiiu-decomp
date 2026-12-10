// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimTimingAttackMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AnimTimingAttackMove::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mIsRound_s, "IsRound");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimTimingAttackMove::init_(sead::Heap* heap) { return true; }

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
BOTW_EXPORT(0x020ccb50, &AnimTimingAttackMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
