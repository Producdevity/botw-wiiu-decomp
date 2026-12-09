// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoMoveWithJump.h"

namespace uking::action {

void KokkoMoveWithJump::loadParams_() {
    botw::abi::call<void>(0x022c7020u, this); // uking::action::KokkoMove::loadParams_
    getStaticParam(&mJumpSpeed_s, "JumpSpeed");
    getStaticParam(&mJumpDir_s, "JumpDir");
    getDynamicParam(&mIsJump_d, "IsJump");
}

bool KokkoMoveWithJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489850u, 0x10489854u, 0x10075b78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489844u, 0x10489840u, 0x10075b68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075b58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075b48u>>(type);
}

BOTW_EXPORT(0x022c7874, &KokkoMoveWithJump::loadParams_);

BOTW_EXPORT(0x022c7710, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022c5eb8u>);
BOTW_EXPORT(0x022c7ce8, &KokkoMoveWithJump::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
