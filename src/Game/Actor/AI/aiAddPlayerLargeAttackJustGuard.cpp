#include "Game/Actor/AI/aiAddPlayerLargeAttackJustGuard.h"

namespace uking::ai {

bool AddPlayerLargeAttackJustGuard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b17cu, 0x1048b180u, 0x100c75a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7594u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7584u>>(type);
}

bool AddPlayerLargeAttackJustGuard::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool AddPlayerLargeAttackJustGuard::isFailed() const { return forwardChildBool<0x24u>(this); }

bool AddPlayerLargeAttackJustGuard::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x024c1798, (&constructAiZero<AddPlayerLargeAttackJustGuard, kAiCtor, 0x100c75d0u>));
BOTW_EXPORT(0x024c1b5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024c1b98, &aiPostLeave);
BOTW_EXPORT(0x024c1ba4, &AddPlayerLargeAttackJustGuard::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c1c60, &AddPlayerLargeAttackJustGuard::isFinished);
BOTW_EXPORT(0x024c1c9c, &AddPlayerLargeAttackJustGuard::isFailed);
BOTW_EXPORT(0x024c1cd8, &AddPlayerLargeAttackJustGuard::isChangeable);
BOTW_EXPORT(0x024c1d14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
