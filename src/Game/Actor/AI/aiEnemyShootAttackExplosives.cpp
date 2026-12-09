#include "Game/Actor/AI/aiEnemyShootAttackExplosives.h"

namespace uking::ai {

bool EnemyShootAttackExplosives::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be48u, 0x1048be44u, 0x100f2410u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc20u, 0x1048bc24u, 0x100f2400u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f23f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f23e0u>>(type);
}

BOTW_EXPORT(0x025f3820, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025f43e8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025f4424, &aiPostLeave);
BOTW_EXPORT(0x025f4430, &EnemyShootAttackExplosives::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
