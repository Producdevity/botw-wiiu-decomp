// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSwarmAttack.h"

namespace uking::action {

bool ForkSwarmAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e38u, 0x10488e3cu, 0x1005a748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005a738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005a728u>>(type);
}

bool ForkSwarmAttack::init_(sead::Heap* heap) { return true; }

void ForkSwarmAttack::loadParams_() {
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mIsAttackOnce_s, "IsAttackOnce");
}

BOTW_EXPORT(0x02225334, &ForkSwarmAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02224c90, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02224ce4, &ForkSwarmAttack::init_);
BOTW_EXPORT(0x02224ff8, &ForkSwarmAttack::loadParams_);

} // namespace uking::action
