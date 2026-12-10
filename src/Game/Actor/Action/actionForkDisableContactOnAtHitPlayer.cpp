// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDisableContactOnAtHitPlayer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkDisableContactOnAtHitPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a08u, 0x10488a0cu, 0x10050584u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889f0u, 0x104889f4u, 0x10050574u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050554u>>(type);
}

bool ForkDisableContactOnAtHitPlayer::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021fa6ccu, this, heap);
}
void ForkDisableContactOnAtHitPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021fa874u, this, params);
}
void ForkDisableContactOnAtHitPlayer::calc_() { botw::abi::tail_call<void>(0x021fabc4u, this); }
void ForkDisableContactOnAtHitPlayer::leave_() { botw::abi::tail_call<void>(0x021fad6cu, this); }
void ForkDisableContactOnAtHitPlayer::loadParams_() {
    botw::abi::tail_call<void>(0x021fad70u, this);
}

BOTW_EXPORT(0x021fc0ac, &ForkDisableContactOnAtHitPlayer::init_);
BOTW_EXPORT(0x021fc0b0, &ForkDisableContactOnAtHitPlayer::enter_);
BOTW_EXPORT(0x021fc0b4, &ForkDisableContactOnAtHitPlayer::calc_);
BOTW_EXPORT(0x021fc0b8, &ForkDisableContactOnAtHitPlayer::leave_);
BOTW_EXPORT(0x021fc0bc, &ForkDisableContactOnAtHitPlayer::loadParams_);
BOTW_EXPORT(0x021fc058, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021fa658u>);
BOTW_EXPORT(0x021fc278, &ForkDisableContactOnAtHitPlayer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x021fbff4,
    &constructActionWithPad<ForkDisableContactOnAtHitPlayer, 0x1005059cu, 0x021fa590u, 0x60u>);

} // namespace uking::action
