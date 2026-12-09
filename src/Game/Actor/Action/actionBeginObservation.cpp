// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeginObservation.h"

namespace uking::action {

void BeginObservation::loadParams_() {
    getMapUnitParam(&mEventFlowName_m, "EventFlowName");
    getMapUnitParam(&mEventFlowEntryName_m, "EventFlowEntryName");
}

bool BeginObservation::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104879ccu, 0x104879d0u, 0x10025184u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10025174u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10025164u>>(type);
}

BOTW_EXPORT(0x0211506c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02115488, &BeginObservation::loadParams_);
BOTW_EXPORT(0x02115e84, &BeginObservation::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
