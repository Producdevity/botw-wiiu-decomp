// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventFlagONAction.h"

namespace uking::action {

void EventFlagONAction::loadParams_() { getDynamicParam(&mFlagName_d, "FlagName"); }

bool EventFlagONAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd6cu, 0x10492c74u, 0x102a4ea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a4e94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a4e84u>>(type);
}

BOTW_EXPORT(0x032b24ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b27e8, &EventFlagONAction::loadParams_);
BOTW_EXPORT(0x032b2dbc, &EventFlagONAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
