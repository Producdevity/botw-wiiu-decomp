#include "Game/Actor/AI/aiTargetDirLRSelect.h"

namespace uking::ai {

bool TargetDirLRSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de70u, 0x1048de6cu, 0x101658bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101658acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016589cu>>(type);
}

bool TargetDirLRSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool TargetDirLRSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetDirLRSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0291eae4, (&constructAiZero<TargetDirLRSelect, kAiCtor, 0x101658f0u>));
BOTW_EXPORT(0x0291eb48, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0291ef3c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0291ef78, &aiPostLeave);
BOTW_EXPORT(0x0291ef84, &TargetDirLRSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0291f040, &TargetDirLRSelect::isChangeable);
BOTW_EXPORT(0x0291f07c, &TargetDirLRSelect::isFailed);
BOTW_EXPORT(0x0291f0b8, &TargetDirLRSelect::isFinished);

} // namespace uking::ai
