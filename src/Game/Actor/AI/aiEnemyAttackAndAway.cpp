// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyAttackAndAway.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool EnemyAttackAndAway::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc1cu, 0x1048bc18u, 0x100e78d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e78c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e78b0u>>(type);
}

void EnemyAttackAndAway::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAwayStartDist_s, "AwayStartDist");
    getStaticParam(&mCheckCliffDist_s, "CheckCliffDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EnemyAttackAndAway::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025905d8, &EnemyAttackAndAway::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0258f6f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0258fd78, &EnemyAttackAndAway::loadParams_);

BOTW_EXPORT(0x02590694, &EnemyAttackAndAway::isChangeable);

} // namespace uking::ai
