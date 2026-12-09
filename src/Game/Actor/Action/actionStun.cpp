// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStun.h"

namespace uking::action {

void Stun::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
}

bool Stun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9dcu, 0x1048a9d8u, 0x100aac98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aac88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aac78u>>(type);
}

BOTW_EXPORT(0x02403bc8, &Stun::loadParams_);
BOTW_EXPORT(0x02403d78, &Stun::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02403e38, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
