// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiScreenAction.h"

namespace uking::action {

void EventPlayUiScreenAction::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mScreenName_d, "ScreenName");
}

bool EventPlayUiScreenAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488440u, 0x10492c9cu, 0x102a5d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5d34u>>(type);
}

BOTW_EXPORT(0x032b6cd4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b70f0, &EventPlayUiScreenAction::loadParams_);
BOTW_EXPORT(0x032b8634, &EventPlayUiScreenAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
