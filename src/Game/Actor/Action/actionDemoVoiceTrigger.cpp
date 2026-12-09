// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoVoiceTrigger.h"

namespace uking::action {

void DemoVoiceTrigger::loadParams_() {
    getDynamicParam(&mIsHideCaption_d, "IsHideCaption");
    getDynamicParam(&mLabel_d, "Label");
    getDynamicParam(&mActorInstance_d, "ActorInstance");
}

bool DemoVoiceTrigger::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd08u, 0x10492918u, 0x1029a38cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029a37cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029a36cu>>(type);
}

BOTW_EXPORT(0x03265df0, &DemoVoiceTrigger::loadParams_);
BOTW_EXPORT(0x0326735c, &DemoVoiceTrigger::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
