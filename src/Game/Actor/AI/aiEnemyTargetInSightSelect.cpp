#include "Game/Actor/AI/aiEnemyTargetInSightSelect.h"

namespace uking::ai {

bool EnemyTargetInSightSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be7cu, 0x1048be80u, 0x100f3484u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f3474u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f3464u>>(type);
}

bool EnemyTargetInSightSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyTargetInSightSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool EnemyTargetInSightSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x025f99b8, (&constructAiZero<EnemyTargetInSightSelect, kAiCtor, 0x100f34bcu>));
BOTW_EXPORT(0x025f9a1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025f9c64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025f9ca0, &aiPostLeave);
BOTW_EXPORT(0x025f9cac, &EnemyTargetInSightSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025f9d68, &EnemyTargetInSightSelect::isChangeable);
BOTW_EXPORT(0x025f9da4, &EnemyTargetInSightSelect::isFailed);
BOTW_EXPORT(0x025f9de0, &EnemyTargetInSightSelect::isFinished);

} // namespace uking::ai
