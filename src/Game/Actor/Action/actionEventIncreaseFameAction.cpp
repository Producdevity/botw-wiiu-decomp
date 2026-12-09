// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventIncreaseFameAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventIncreaseFameAction::loadParams_() { getDynamicParam(&mValue_d, "Value"); }

bool EventIncreaseFameAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd70u, 0x10492c78u, 0x102a50c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a50b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a50a8u>>(type);
}

BOTW_EXPORT(0x032b2e78, &constructAction<EventIncreaseFameAction, 0x102a50f0u>);
BOTW_EXPORT(0x032b2fc8, &EventIncreaseFameAction::loadParams_);
BOTW_EXPORT(0x032b33b0, &EventIncreaseFameAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b346c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
