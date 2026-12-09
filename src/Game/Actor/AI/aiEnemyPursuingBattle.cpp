#include "Game/Actor/AI/aiEnemyPursuingBattle.h"

namespace uking::ai {

bool EnemyPursuingBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyPursuingBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bde0u, 0x1048bddcu, 0x100ef810u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100ef800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ef7f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ef7e0u>>(type);
}

BOTW_EXPORT(0x025d57b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025d6334, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025d6370, &aiPostLeave);
BOTW_EXPORT(0x025d637c, &EnemyPursuingBattle::isChangeable);
BOTW_EXPORT(0x025d63f8, &EnemyPursuingBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
