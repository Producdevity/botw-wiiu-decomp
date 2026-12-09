// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOpenMessageTips.h"

namespace uking::action {

void EventOpenMessageTips::loadParams_() {
    getDynamicParam(&mTipsType_d, "TipsType");
    getDynamicParam(&mMessageId_d, "MessageId");
}

bool EventOpenMessageTips::init_(sead::Heap* heap) { return true; }

void EventOpenMessageTips::leave_() {}

bool EventOpenMessageTips::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883fcu, 0x10488400u, 0x1003f5f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f5e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f5d0u>>(type);
}

BOTW_EXPORT(0x021acf54, &EventOpenMessageTips::loadParams_);

BOTW_EXPORT(0x021aca64, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021acab8, &EventOpenMessageTips::init_);
BOTW_EXPORT(0x021acf50, &EventOpenMessageTips::leave_);
BOTW_EXPORT(0x021adbf8, &EventOpenMessageTips::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
