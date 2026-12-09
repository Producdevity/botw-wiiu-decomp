// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRideEnemyNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void HorseRideEnemyNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mSightAwarenessScale_s, "SightAwarenessScale");
}

bool HorseRideEnemyNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025c2384u, this, heap);
}

void HorseRideEnemyNormal::leave_() { botw::abi::call<void>(0x025c6c00u, this); }

bool HorseRideEnemyNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c62cu, 0x1048c630u, 0x101118b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x101118a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10111898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10111888u>>(type);
}

BOTW_EXPORT(0x026c5bd0, &HorseRideEnemyNormal::loadParams_);

BOTW_EXPORT(0x026c5998, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x026c59ec, &HorseRideEnemyNormal::init_);
BOTW_EXPORT(0x026c5bcc, &HorseRideEnemyNormal::leave_);
BOTW_EXPORT(0x026c6068, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c60d4, &HorseRideEnemyNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
