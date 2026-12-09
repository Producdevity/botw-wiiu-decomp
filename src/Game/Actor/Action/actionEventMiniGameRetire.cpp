// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventMiniGameRetire.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventMiniGameRetire::loadParams_() { getDynamicParam(&mTextType_d, "TextType"); }

bool EventMiniGameRetire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883c4u, 0x104883c8u, 0x1003eaacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003ea9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003ea8cu>>(type);
}

BOTW_EXPORT(0x021a7dd0, &constructAction<EventMiniGameRetire, 0x1003eadcu>);
BOTW_EXPORT(0x021a7e3c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a7ea0, &EventMiniGameRetire::loadParams_);
BOTW_EXPORT(0x021a8494, &EventMiniGameRetire::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
