#include "Game/Actor/AI/aiEnemyRoamViewItem.h"

namespace uking::ai {

bool EnemyRoamViewItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be1cu, 0x1048be20u, 0x100f1220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f1210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f1200u>>(type);
}

void EnemyRoamViewItem::loadParams_() {
    getDynamicParam(&mIsChanged_d, "IsChanged");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x025e6290, &EnemyRoamViewItem::loadParams_);
BOTW_EXPORT(0x025e5ed8, (&constructAiZero<EnemyRoamViewItem, kAiCtor, 0x100f12bcu>));
BOTW_EXPORT(0x025e5f64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025e6d20, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025e6d5c, &aiPostLeave);
BOTW_EXPORT(0x025e6d68, &EnemyRoamViewItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
