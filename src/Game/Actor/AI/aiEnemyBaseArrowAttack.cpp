#include "Game/Actor/AI/aiEnemyBaseArrowAttack.h"

namespace uking::ai {

bool EnemyBaseArrowAttack::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyBaseArrowAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc20u, 0x1048bc24u, 0x100e7ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e7ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e7aa0u>>(type);
}

void EnemyBaseArrowAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02590840, &EnemyBaseArrowAttack::loadParams_);
BOTW_EXPORT(0x025906d0, (&constructAiZero<EnemyBaseArrowAttack, kAiCtor, 0x100e7bd8u>));
BOTW_EXPORT(0x0259075c, &EnemyBaseArrowAttack::isChangeable);
BOTW_EXPORT(0x02591780, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025917bc, &aiPostLeave);
BOTW_EXPORT(0x025917c8, &EnemyBaseArrowAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02591884, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
