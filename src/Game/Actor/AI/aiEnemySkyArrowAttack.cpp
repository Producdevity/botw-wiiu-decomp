#include "Game/Actor/AI/aiEnemySkyArrowAttack.h"

namespace uking::ai {

bool EnemySkyArrowAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be54u, 0x1048be58u, 0x100f27d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc20u, 0x1048bc24u, 0x100f27c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f27b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f27a0u>>(type);
}

void EnemySkyArrowAttack::loadParams_() { botw::abi::call<void>(0x02590840u, this); }

BOTW_EXPORT(0x025f5120, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025f572c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025f5768, &aiPostLeave);
BOTW_EXPORT(0x025f5774, &EnemySkyArrowAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x025f50bc, (&constructAiZero<EnemySkyArrowAttack, 0x025906d0u, 0x100f286cu, 0x0u>));
BOTW_EXPORT(0x025f5188, &EnemySkyArrowAttack::loadParams_);

} // namespace uking::ai
