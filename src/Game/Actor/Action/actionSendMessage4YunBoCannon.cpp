// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendMessage4YunBoCannon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SendMessage4YunBoCannon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a424u, 0x1048a428u, 0x10098c30u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a41cu, 0x1048a420u, 0x10098c20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10098c00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10098bf0u>>(type);
}

bool SendMessage4YunBoCannon::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0239a1acu, this, heap);
}
void SendMessage4YunBoCannon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0239a1b4u, this, params);
}
void SendMessage4YunBoCannon::calc_() { botw::abi::tail_call<void>(0x0239a214u, this); }
void SendMessage4YunBoCannon::leave_() { botw::abi::tail_call<void>(0x0239a218u, this); }

void SendMessage4YunBoCannon::loadParams_() {
    botw::abi::call<void>(0x0239a238u, this);
    getStaticParam(&mMsgType_s, "MsgType");
}

BOTW_EXPORT(0x0239a4e8, &SendMessage4YunBoCannon::loadParams_);
BOTW_EXPORT(0x0239a4d8, &SendMessage4YunBoCannon::init_);
BOTW_EXPORT(0x0239a4dc, &SendMessage4YunBoCannon::enter_);
BOTW_EXPORT(0x0239a4e0, &SendMessage4YunBoCannon::calc_);
BOTW_EXPORT(0x0239a4e4, &SendMessage4YunBoCannon::leave_);
BOTW_EXPORT(0x0239a484, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0239a158u>);
BOTW_EXPORT(0x0239a990, &SendMessage4YunBoCannon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0239a418,
            &constructActionWithPad<SendMessage4YunBoCannon, 0x10098c50u, 0x0239a0ecu, 0x4u>);

} // namespace uking::action
