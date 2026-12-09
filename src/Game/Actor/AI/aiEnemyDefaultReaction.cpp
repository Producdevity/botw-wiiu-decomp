// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyDefaultReaction::loadParams_() {
    getStaticParam(&mJustGuardTimesMin_s, "JustGuardTimesMin");
    getStaticParam(&mJustGuardTimesMax_s, "JustGuardTimesMax");
    getStaticParam(&mSmallDamageCancelTimes_s, "SmallDamageCancelTimes");
    getStaticParam(&mInComboSmallDamageNoCancel_s, "InComboSmallDamageNoCancel");
}

bool EnemyDefaultReaction::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyDefaultReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x100e9760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e9750u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e9740u>>(type);
}

BOTW_EXPORT(0x025a1c34, &EnemyDefaultReaction::loadParams_);

BOTW_EXPORT(0x025a0408, &EnemyDefaultReaction::isChangeable);
BOTW_EXPORT(0x025a2760, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a27a8, &EnemyDefaultReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025a2864, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
