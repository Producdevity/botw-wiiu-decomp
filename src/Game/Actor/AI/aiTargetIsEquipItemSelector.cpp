#include "Game/Actor/AI/aiTargetIsEquipItemSelector.h"

namespace uking::ai {

bool TargetIsEquipItemSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dec4u, 0x1048dec8u, 0x10166a5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10166a4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10166a3cu>>(type);
}

bool TargetIsEquipItemSelector::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool TargetIsEquipItemSelector::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0292321c, (&constructAiZero<TargetIsEquipItemSelector, kAiCtor, 0x10166adcu>));
BOTW_EXPORT(0x02923288, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02923fb0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02923fec, &aiPostLeave);
BOTW_EXPORT(0x02923ff8, &TargetIsEquipItemSelector::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x029240b4, &TargetIsEquipItemSelector::isFinished);
BOTW_EXPORT(0x02924118, &TargetIsEquipItemSelector::isFailed);

} // namespace uking::ai
