#include "Game/Actor/AI/aiTargetStateSelect.h"

namespace uking::ai {

bool TargetStateSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dfa8u, 0x1048dfacu, 0x101695ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101695dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101695ccu>>(type);
}

bool TargetStateSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool TargetStateSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02931758, (&constructAiZero<TargetStateSelect, kAiCtor, 0x10169698u>));
BOTW_EXPORT(0x029317bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02932084, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029320c0, &aiPostLeave);
BOTW_EXPORT(0x029320cc, &TargetStateSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x029321fc, &TargetStateSelect::isFinished);
BOTW_EXPORT(0x02932260, &TargetStateSelect::isFailed);

} // namespace uking::ai
