// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingActorDamageBase.h"

namespace uking::action {

void FlyingActorDamageBase::loadParams_() {
    botw::abi::call<void>(0x021d84e4u,
                          this); // uking::action::FlyingCharacterFreeFallBase::loadParams_
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceSmallSwordL_s, "HitImpactForceSmallSwordL");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceLargeSwordL_s, "HitImpactForceLargeSwordL");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
    getStaticParam(&mHitImpactForceSpearL_s, "HitImpactForceSpearL");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mLastSpeedRatio_s, "LastSpeedRatio");
    getStaticParam(&mPosReduceRatioOnGround_s, "PosReduceRatioOnGround");
    getStaticParam(&mRotReduceRatioOnGround_s, "RotReduceRatioOnGround");
    getStaticParam(&mIsCheckFallASFinished_s, "IsCheckFallASFinished");
    getStaticParam(&mIsIgnoreSameAS4Fall_s, "IsIgnoreSameAS4Fall");
    getStaticParam(&mIsIgnoreSameAS4OnGround_s, "IsIgnoreSameAS4OnGround");
    getStaticParam(&mFallAS_s, "FallAS");
    getStaticParam(&mOnGroundAS_s, "OnGroundAS");
}

bool FlyingActorDamageBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488688u, 0x10488684u, 0x100471e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x100471d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100471c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100471b8u>>(type);
}

bool FlyingActorDamageBase::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d8208u, this, heap);
}
void FlyingActorDamageBase::leave_() { botw::abi::tail_call<void>(0x021d8494u, this); }

BOTW_EXPORT(0x021d5514, &FlyingActorDamageBase::init_);
BOTW_EXPORT(0x021d5a28, &FlyingActorDamageBase::leave_);
BOTW_EXPORT(0x021d5a2c, &FlyingActorDamageBase::loadParams_);

BOTW_EXPORT(0x021d54c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d81a8u>);
BOTW_EXPORT(0x021d6128, &FlyingActorDamageBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
