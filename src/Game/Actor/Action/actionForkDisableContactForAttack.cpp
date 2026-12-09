// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDisableContactForAttack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkDisableContactForAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a00u, 0x10488a04u, 0x1005042cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104889f0u, 0x104889f4u, 0x1005041cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005040cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100503fcu>>(type);
}

bool ForkDisableContactForAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021fa6ccu, this, heap);
}
void ForkDisableContactForAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021fa874u, this, params);
}
void ForkDisableContactForAttack::calc_() { botw::abi::tail_call<void>(0x021fabc4u, this); }
void ForkDisableContactForAttack::leave_() { botw::abi::tail_call<void>(0x021fad6cu, this); }
void ForkDisableContactForAttack::loadParams_() { botw::abi::tail_call<void>(0x021fad70u, this); }

BOTW_EXPORT(0x021fbdc8, &ForkDisableContactForAttack::init_);
BOTW_EXPORT(0x021fbdcc, &ForkDisableContactForAttack::enter_);
BOTW_EXPORT(0x021fbdd0, &ForkDisableContactForAttack::calc_);
BOTW_EXPORT(0x021fbdd4, &ForkDisableContactForAttack::leave_);
BOTW_EXPORT(0x021fbdd8, &ForkDisableContactForAttack::loadParams_);
BOTW_EXPORT(0x021fbd74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021fa658u>);
BOTW_EXPORT(0x021fbef8, &ForkDisableContactForAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021fbd10,
            &constructActionWithPad<ForkDisableContactForAttack, 0x10050444u, 0x021fa590u, 0x60u>);

} // namespace uking::action
