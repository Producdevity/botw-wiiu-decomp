#include "Game/Actor/AI/aiTargetDirLRInHideSelect.h"

namespace uking::ai {

bool TargetDirLRInHideSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool TargetDirLRInHideSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetDirLRInHideSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetDirLRInHideSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de78u, 0x1048de74u, 0x10165758u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048de70u, 0x1048de6cu, 0x10165748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10165738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10165728u>>(type);
}

BOTW_EXPORT(0x0291e5c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0291eb48u>);
BOTW_EXPORT(0x0291e8ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0291e928, &aiPostLeave);
BOTW_EXPORT(0x0291e934, &TargetDirLRInHideSelect::isChangeable);
BOTW_EXPORT(0x0291e970, &TargetDirLRInHideSelect::isFailed);
BOTW_EXPORT(0x0291e9ac, &TargetDirLRInHideSelect::isFinished);
BOTW_EXPORT(0x0291e9e8, &TargetDirLRInHideSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
