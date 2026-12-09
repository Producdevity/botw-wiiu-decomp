// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventFlagOFFAction.h"

namespace uking::action {

void EventFlagOFFAction::loadParams_() { getDynamicParam(&mFlagName_d, "FlagName"); }

bool EventFlagOFFAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd68u, 0x10492c70u, 0x102a4c80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a4c70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a4c60u>>(type);
}

BOTW_EXPORT(0x032b1a68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b1d88, &EventFlagOFFAction::loadParams_);
BOTW_EXPORT(0x032b235c, &EventFlagOFFAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
