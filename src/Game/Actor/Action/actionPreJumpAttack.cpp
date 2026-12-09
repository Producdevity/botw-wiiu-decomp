// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPreJumpAttack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PreJumpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a114u, 0x1048a118u, 0x1008f9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a100u, 0x1048a0fcu, 0x1008f9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008f9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008f9b8u>>(type);
}

bool PreJumpAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023611d4u, this, heap);
}
void PreJumpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x023611dcu, this, params);
}
void PreJumpAttack::calc_() { botw::abi::tail_call<void>(0x023612b0u, this); }
void PreJumpAttack::leave_() { botw::abi::tail_call<void>(0x023615c4u, this); }
void PreJumpAttack::loadParams_() { botw::abi::tail_call<void>(0x023615d4u, this); }

BOTW_EXPORT(0x02362a4c, &PreJumpAttack::init_);
BOTW_EXPORT(0x02362a50, &PreJumpAttack::enter_);
BOTW_EXPORT(0x02362a54, &PreJumpAttack::calc_);
BOTW_EXPORT(0x02362a58, &PreJumpAttack::leave_);
BOTW_EXPORT(0x02362a5c, &PreJumpAttack::loadParams_);
BOTW_EXPORT(0x023629f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0236114cu>);
BOTW_EXPORT(0x02362b00, &PreJumpAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02362994, &constructActionWithPad<PreJumpAttack, 0x1008f9f8u, 0x0236101cu, 0x50u>);

} // namespace uking::action
