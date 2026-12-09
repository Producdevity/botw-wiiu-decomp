#include "Game/Actor/AI/aiInForceEnemyLostAreaSelect.h"

namespace uking::ai {

bool InForceEnemyLostAreaSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6bcu, 0x1048c6c0u, 0x10113520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10113510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10113500u>>(type);
}

bool InForceEnemyLostAreaSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool InForceEnemyLostAreaSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x026d166c, (&constructAiZero<InForceEnemyLostAreaSelect, kAiCtor, 0x10113558u>));
BOTW_EXPORT(0x026d16d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d18c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d1904, &aiPostLeave);
BOTW_EXPORT(0x026d1910, &InForceEnemyLostAreaSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d19cc, &InForceEnemyLostAreaSelect::isFinished);
BOTW_EXPORT(0x026d1a08, &InForceEnemyLostAreaSelect::isFailed);

} // namespace uking::ai
