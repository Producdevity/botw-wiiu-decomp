#include "Game/Actor/AI/aiEnemyTreeWeaponSearchOrBattle.h"

namespace uking::ai {

bool EnemyTreeWeaponSearchOrBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be98u, 0x1048be94u, 0x100f3970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f3960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f3950u>>(type);
}

BOTW_EXPORT(0x025fc9ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025fca28, &aiPostLeave);
BOTW_EXPORT(0x025fca34, &EnemyTreeWeaponSearchOrBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
