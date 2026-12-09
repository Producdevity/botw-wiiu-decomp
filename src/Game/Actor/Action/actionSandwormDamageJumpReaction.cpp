// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormDamageJumpReaction.h"

namespace uking::action {

void SandwormDamageJumpReaction::loadParams_() {
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mReduceGravityRate_s, "ReduceGravityRate");
    getStaticParam(&mReduceRotRate_s, "ReduceRotRate");
    getStaticParam(&mWaitASFinish_s, "WaitASFinish");
    getStaticParam(&mWaitSandOffset_s, "WaitSandOffset");
    getStaticParam(&mASName_s, "ASName");
}

bool SandwormDamageJumpReaction::init_(sead::Heap* heap) { return true; }

void SandwormDamageJumpReaction::leave_() {}

bool SandwormDamageJumpReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3c4u, 0x1048a3c8u, 0x10097894u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097884u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097874u>>(type);
}

BOTW_EXPORT(0x023942d4, &SandwormDamageJumpReaction::loadParams_);

BOTW_EXPORT(0x02393f10, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02393f64, &SandwormDamageJumpReaction::init_);
BOTW_EXPORT(0x023942d0, &SandwormDamageJumpReaction::leave_);
BOTW_EXPORT(0x023946c4, &SandwormDamageJumpReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
