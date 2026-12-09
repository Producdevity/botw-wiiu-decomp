// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendMessage.h"

namespace uking::action {

bool SendMessage::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a41cu, 0x1048a420u, 0x10098ac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10098ab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10098aa4u>>(type);
}

bool SendMessage::init_(sead::Heap* heap) { return true; }

void SendMessage::loadParams_() { getStaticParam(&mSendTiming_s, "SendTiming"); }

BOTW_EXPORT(0x0239a358, &SendMessage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0239a158, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239a1ac, &SendMessage::init_);
BOTW_EXPORT(0x0239a238, &SendMessage::loadParams_);

} // namespace uking::action
