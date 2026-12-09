// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPickOutFromPorch.h"

namespace uking::action {

bool EventPickOutFromPorch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488404u, 0x10488408u, 0x1003f830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f7b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f7a8u>>(type);
}

bool EventPickOutFromPorch::init_(sead::Heap* heap) { return true; }

void EventPickOutFromPorch::leave_() {}

void EventPickOutFromPorch::loadParams_() {
    getStaticParam(&mPickOutItemType_s, "PickOutItemType");
    getDynamicParam(&mIsUseCarryBox_d, "IsUseCarryBox");
}

BOTW_EXPORT(0x021ae894, &EventPickOutFromPorch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021add88, &EventPickOutFromPorch::init_);
BOTW_EXPORT(0x021ae0a0, &EventPickOutFromPorch::leave_);
BOTW_EXPORT(0x021ae0a4, &EventPickOutFromPorch::loadParams_);

} // namespace uking::action
