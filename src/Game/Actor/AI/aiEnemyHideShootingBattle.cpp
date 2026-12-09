#include "Game/Actor/AI/aiEnemyHideShootingBattle.h"

namespace uking::ai {

bool EnemyHideShootingBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd10u, 0x1048bd14u, 0x100ebe8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ebe7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ebe6cu>>(type);
}

bool EnemyHideShootingBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyHideShootingBattle::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x025b56f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025b6068, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b60a4, &aiPostLeave);
BOTW_EXPORT(0x025b60b0, &EnemyHideShootingBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025b616c, &EnemyHideShootingBattle::isChangeable);

BOTW_EXPORT(0x025b61a8, &EnemyHideShootingBattle::isFailed);

} // namespace uking::ai
