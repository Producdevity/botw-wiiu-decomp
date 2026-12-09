#include "Game/Actor/AI/aiEnemyTargetGearSelect.h"

namespace uking::ai {

bool EnemyTargetGearSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be6cu, 0x1048be70u, 0x100f30fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f30ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f30dcu>>(type);
}

bool EnemyTargetGearSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyTargetGearSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x025f8c78, (&constructAiZero<EnemyTargetGearSelect, kAiCtor, 0x100f3198u>));
BOTW_EXPORT(0x025f8ce8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025f9170, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025f91ac, &aiPostLeave);
BOTW_EXPORT(0x025f91b8, &EnemyTargetGearSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x025f9274, &EnemyTargetGearSelect::isFinished);
BOTW_EXPORT(0x025f92d8, &EnemyTargetGearSelect::isFailed);

} // namespace uking::ai
