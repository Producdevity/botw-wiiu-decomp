// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendMessage.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SendMessage::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a41cu, 0x1048a420u, 0x10098ac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10098ab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10098aa4u>>(type);
}

bool SendMessage::init_(sead::Heap* heap) { return true; }

void SendMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (*mSendTiming_s == 0)
        detail::vcallAt<void>(this, 0x0c, 0x104);
    mFlags.set(Flag_Changeable);
    detail::setFinished(this);
}

void SendMessage::loadParams_() { getStaticParam(&mSendTiming_s, "SendTiming"); }

void SendMessage::calc_() {}

void SendMessage::leave_() {
    if (static_cast<s32>(*detail::ptrOf(mSendTiming_s)) == 1)
        detail::vcallAt<void>(this, 0x0c, 0x104);
}

void SendMessage::doSendMessage() {}

BOTW_EXPORT(0x0239a358, &SendMessage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0239a158, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239a1ac, &SendMessage::init_);
BOTW_EXPORT(0x0239a1b4, &SendMessage::enter_);
BOTW_EXPORT(0x0239a218, &SendMessage::leave_);
BOTW_EXPORT(0x0239a238, &SendMessage::loadParams_);
BOTW_EXPORT(0x0239a414, &SendMessage::doSendMessage);

BOTW_EXPORT(0x0239a0ec, &constructAction<SendMessage, 0x10098ae8u>);
BOTW_EXPORT(0x0239a214, &SendMessage::calc_);

} // namespace uking::action
