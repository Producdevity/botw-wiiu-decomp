// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKnockBackHitImpactForce.h"

namespace uking::action {

void KnockBackHitImpactForce::loadParams_() {
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceSmallSwordL_s, "HitImpactForceSmallSwordL");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceLargeSwordL_s, "HitImpactForceLargeSwordL");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
    getStaticParam(&mHitImpactForceSpearL_s, "HitImpactForceSpearL");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mHighSpeedY_s, "HighSpeedY");
    getStaticParam(&mVelReduceY_s, "VelReduceY");
}

bool KnockBackHitImpactForce::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x10075268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10075258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075238u>>(type);
}

bool KnockBackHitImpactForce::isChangeable() const { return true; }

BOTW_EXPORT(0x022c4d7c, &KnockBackHitImpactForce::loadParams_);

BOTW_EXPORT(0x022c51c8, &KnockBackHitImpactForce::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022c52c4, &KnockBackHitImpactForce::isChangeable);
BOTW_EXPORT(0x022c52e4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
