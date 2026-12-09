// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventWaitFrameAction.h"

namespace uking::action {

void EventWaitFrameAction::loadParams_() { getDynamicParam(&mFrame_d, "Frame"); }

bool EventWaitFrameAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fda8u, 0x10492cb4u, 0x102a67d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a67c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a67b0u>>(type);
}

BOTW_EXPORT(0x032baa98, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032babc8, &EventWaitFrameAction::loadParams_);
BOTW_EXPORT(0x032bafa4, &EventWaitFrameAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
