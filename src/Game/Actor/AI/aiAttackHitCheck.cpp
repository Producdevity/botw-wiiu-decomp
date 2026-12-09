#include "Game/Actor/AI/aiAttackHitCheck.h"

namespace uking::ai {

bool AttackHitCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b548u, 0x1048b54cu, 0x100d229cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d228cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d227cu>>(type);
}

BOTW_EXPORT(0x025071b4, (&constructAiZero<AttackHitCheck, kAiCtor, 0x100d22d4u>));
BOTW_EXPORT(0x02507220, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025074f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02507530, &aiPostLeave);
BOTW_EXPORT(0x0250753c, &AttackHitCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
