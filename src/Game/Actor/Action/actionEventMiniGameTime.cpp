// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventMiniGameTime.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventMiniGameTime::loadParams_() {
    getDynamicParam(&mCountMode_d, "CountMode");
    getDynamicParam(&mCountStartTime_d, "CountStartTime");
    getDynamicParam(&mMaxTime_d, "MaxTime");
    getDynamicParam(&mIsShowTimeUI_d, "IsShowTimeUI");
}

bool EventMiniGameTime::init_(sead::Heap* heap) { return true; }

void EventMiniGameTime::leave_() {}

bool EventMiniGameTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883d4u, 0x104883d8u, 0x1003ed4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003ed3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003ed2cu>>(type);
}

BOTW_EXPORT(0x021a8f48, &EventMiniGameTime::loadParams_);

BOTW_EXPORT(0x021a8d1c, &constructAction<EventMiniGameTime, 0x1003eda4u>);
BOTW_EXPORT(0x021a8dac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a8e00, &EventMiniGameTime::init_);
BOTW_EXPORT(0x021a8f44, &EventMiniGameTime::leave_);
BOTW_EXPORT(0x021a9a38, &EventMiniGameTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
