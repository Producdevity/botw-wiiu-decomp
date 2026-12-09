// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDisableContactLayerTrigger.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventDisableContactLayerTrigger::loadParams_() {
    getDynamicParam(&mContactType_d, "ContactType");
}

bool EventDisableContactLayerTrigger::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488338u, 0x1048833cu, 0x1003d554u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d544u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d534u>>(type);
}

BOTW_EXPORT(0x021a1ad0, &constructAction<EventDisableContactLayerTrigger, 0x1003d578u>);
BOTW_EXPORT(0x021a1b3c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a1bd8, &EventDisableContactLayerTrigger::loadParams_);
BOTW_EXPORT(0x021a1ff8, &EventDisableContactLayerTrigger::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
