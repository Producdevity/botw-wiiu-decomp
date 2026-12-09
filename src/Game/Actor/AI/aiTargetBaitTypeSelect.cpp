#include "Game/Actor/AI/aiTargetBaitTypeSelect.h"

namespace uking::ai {

bool TargetBaitTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de4cu, 0x1048de50u, 0x10165090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10165080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10165070u>>(type);
}

bool TargetBaitTypeSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetBaitTypeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0291bff8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0291c3e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0291c41c, &aiPostLeave);
BOTW_EXPORT(0x0291c428, &TargetBaitTypeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0291c4e4, &TargetBaitTypeSelect::isFailed);
BOTW_EXPORT(0x0291c520, &TargetBaitTypeSelect::isFinished);

} // namespace uking::ai
