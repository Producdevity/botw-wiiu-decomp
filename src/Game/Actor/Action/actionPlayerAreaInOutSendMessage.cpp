// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerAreaInOutSendMessage.h"

namespace uking::action {

void PlayerAreaInOutSendMessage::loadParams_() {
    botw::abi::call<void>(0x020deda0u, this); // uking::action::AreaInOutSendMessage::loadParams_
    getStaticParam(&mMessageSet_s, "MessageSet");
}

bool PlayerAreaInOutSendMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0a4u, 0x1048a0a8u, 0x1008e5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487654u, 0x10487658u, 0x1008e588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1008e578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008e568u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008e558u>>(type);
}

void PlayerAreaInOutSendMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020deb88u, this, params);
}
void PlayerAreaInOutSendMessage::calc_() { botw::abi::tail_call<void>(0x020debe8u, this); }
void PlayerAreaInOutSendMessage::leave_() { botw::abi::tail_call<void>(0x020debecu, this); }

BOTW_EXPORT(0x0235c9f8, &PlayerAreaInOutSendMessage::enter_);
BOTW_EXPORT(0x0235c9fc, &PlayerAreaInOutSendMessage::calc_);
BOTW_EXPORT(0x0235ca00, &PlayerAreaInOutSendMessage::leave_);
BOTW_EXPORT(0x0235ca04, &PlayerAreaInOutSendMessage::loadParams_);

BOTW_EXPORT(0x0235ccc0, &PlayerAreaInOutSendMessage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
