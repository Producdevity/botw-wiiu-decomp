// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyAreaInOutSendMessage.h"

namespace uking::action {

bool EnemyAreaInOutSendMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488158u, 0x1048815cu, 0x100389e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487654u, 0x10487658u, 0x100389d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x100389c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100389b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100389a8u>>(type);
}

void EnemyAreaInOutSendMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020deb88u, this, params);
}
void EnemyAreaInOutSendMessage::calc_() { botw::abi::tail_call<void>(0x020debe8u, this); }
void EnemyAreaInOutSendMessage::leave_() { botw::abi::tail_call<void>(0x020debecu, this); }

void EnemyAreaInOutSendMessage::loadParams_() {
    botw::abi::call<void>(0x020deda0u, this);
    getStaticParam(&mMessageID_s, "MessageID");
}

BOTW_EXPORT(0x0218350c, &EnemyAreaInOutSendMessage::loadParams_);
BOTW_EXPORT(0x02183500, &EnemyAreaInOutSendMessage::enter_);
BOTW_EXPORT(0x02183504, &EnemyAreaInOutSendMessage::calc_);
BOTW_EXPORT(0x02183508, &EnemyAreaInOutSendMessage::leave_);
BOTW_EXPORT(0x02183708, &EnemyAreaInOutSendMessage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
