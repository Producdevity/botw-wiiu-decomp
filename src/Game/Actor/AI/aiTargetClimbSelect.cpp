#include "Game/Actor/AI/aiTargetClimbSelect.h"

namespace uking::ai {

bool TargetClimbSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de64u, 0x1048de68u, 0x1016559cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016558cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016557cu>>(type);
}

bool TargetClimbSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetClimbSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0291dd84, (&constructAiZero<TargetClimbSelect, kAiCtor, 0x10165618u>));
BOTW_EXPORT(0x0291dde8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0291e3bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0291e3f8, &aiPostLeave);
BOTW_EXPORT(0x0291e404, &TargetClimbSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0291e4c0, &TargetClimbSelect::isFinished);

BOTW_EXPORT(0x0291e4fc, &TargetClimbSelect::isFailed);

} // namespace uking::ai
