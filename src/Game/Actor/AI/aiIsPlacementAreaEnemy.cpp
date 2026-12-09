#include "Game/Actor/AI/aiIsPlacementAreaEnemy.h"

namespace uking::ai {

bool IsPlacementAreaEnemy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c730u, 0x1048c734u, 0x10114d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10114d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10114d48u>>(type);
}

bool IsPlacementAreaEnemy::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool IsPlacementAreaEnemy::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x026d8828, (&constructAiZero<IsPlacementAreaEnemy, kAiCtor, 0x10114dacu>));
BOTW_EXPORT(0x026d8894, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d8c74, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d8cb0, &aiPostLeave);
BOTW_EXPORT(0x026d8cbc, &IsPlacementAreaEnemy::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d8d78, &IsPlacementAreaEnemy::isFinished);
BOTW_EXPORT(0x026d8db4, &IsPlacementAreaEnemy::isFailed);

} // namespace uking::ai
