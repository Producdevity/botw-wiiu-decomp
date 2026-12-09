#include "Game/Actor/AI/aiEnemyVacuumWeaponTypeSelect.h"

namespace uking::ai {

bool EnemyVacuumWeaponTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bebcu, 0x1048bec0u, 0x100f4138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f4128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f4118u>>(type);
}

BOTW_EXPORT(0x025fdc9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025fe308, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025fe344, &aiPostLeave);
BOTW_EXPORT(0x025fe350, &EnemyVacuumWeaponTypeSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
