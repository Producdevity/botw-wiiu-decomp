#include "Game/Actor/AI/aiTargetNPCTypeSelector.h"

namespace uking::ai {

bool TargetNPCTypeSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df0cu, 0x1048df10u, 0x10167874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10167864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10167854u>>(type);
}

bool TargetNPCTypeSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetNPCTypeSelector::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetNPCTypeSelector::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x029276d4, (&constructAiZero<TargetNPCTypeSelector, kAiCtor, 0x101678c4u>));
BOTW_EXPORT(0x02927738, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02927ec4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02927f00, &aiPostLeave);
BOTW_EXPORT(0x02927f0c, &TargetNPCTypeSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02927fc8, &TargetNPCTypeSelector::isFinished);
BOTW_EXPORT(0x02928004, &TargetNPCTypeSelector::isFailed);
BOTW_EXPORT(0x02928040, &TargetNPCTypeSelector::isChangeable);

} // namespace uking::ai
