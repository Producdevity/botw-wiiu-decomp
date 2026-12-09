#include "Game/Actor/AI/aiInTerritorySelector.h"

namespace uking::ai {

bool InTerritorySelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6ecu, 0x1048c6f0u, 0x10114084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10114074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10114064u>>(type);
}

bool InTerritorySelector::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool InTerritorySelector::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x026d4cdc, (&constructAiZero<InTerritorySelector, kAiCtor, 0x101140dcu>));
BOTW_EXPORT(0x026d4d48, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d5388, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d53c4, &aiPostLeave);
BOTW_EXPORT(0x026d53d0, &InTerritorySelector::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026d548c, &InTerritorySelector::isFinished);
BOTW_EXPORT(0x026d54f0, &InTerritorySelector::isFailed);

} // namespace uking::ai
