// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLinearFlyAttack.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LinearFlyAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048998cu, 0x10489990u, 0x10079d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489984u, 0x10489988u, 0x10079d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079d38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079d28u>>(type);
}

bool LinearFlyAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e620cu, this, heap);
}
void LinearFlyAttack::calc_() { botw::abi::tail_call<void>(0x022e66d0u, this); }
void LinearFlyAttack::leave_() { botw::abi::tail_call<void>(0x022e69e0u, this); }
void LinearFlyAttack::loadParams_() { botw::abi::tail_call<void>(0x022e6a50u, this); }

void LinearFlyAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022e6408u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10079d6cu), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x022e5da4, &LinearFlyAttack::enter_);
BOTW_EXPORT(0x022e5da0, &LinearFlyAttack::init_);
BOTW_EXPORT(0x022e5df4, &LinearFlyAttack::calc_);
BOTW_EXPORT(0x022e5df8, &LinearFlyAttack::leave_);
BOTW_EXPORT(0x022e5dfc, &LinearFlyAttack::loadParams_);
BOTW_EXPORT(0x022e5eb4, &LinearFlyAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022e5fb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e6184u>);

BOTW_EXPORT(0x022e5d3c, &constructActionWithPad<LinearFlyAttack, 0x10079d78u, 0x022e6004u, 0x8cu>);

} // namespace uking::action
