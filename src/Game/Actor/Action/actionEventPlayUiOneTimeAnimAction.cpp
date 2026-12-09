// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiOneTimeAnimAction.h"

namespace uking::action {

void EventPlayUiOneTimeAnimAction::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mScreenName_d, "ScreenName");
    getDynamicParam(&mAnimName_d, "AnimName");
}

bool EventPlayUiOneTimeAnimAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488438u, 0x1048843cu, 0x100402ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100402dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100402ccu>>(type);
}

BOTW_EXPORT(0x021b2000, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b2488, &EventPlayUiOneTimeAnimAction::loadParams_);
BOTW_EXPORT(0x021b36ec, &EventPlayUiOneTimeAnimAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
