// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiOPTextAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventPlayUiOPTextAction::leave_() {
    detail::vcallAt<void>(detail::ptrOf(mUiObj), 0x0c, 0x264);
}

void EventPlayUiOPTextAction::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mTextType_d, "TextType");
}

bool EventPlayUiOPTextAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048844cu, 0x10488450u, 0x100406dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100406ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100406bcu>>(type);
}

BOTW_EXPORT(0x021b385c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b3c28, &EventPlayUiOPTextAction::leave_);
BOTW_EXPORT(0x021b3c3c, &EventPlayUiOPTextAction::loadParams_);
BOTW_EXPORT(0x021b482c, &EventPlayUiOPTextAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
