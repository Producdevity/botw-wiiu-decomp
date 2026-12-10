// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLiftTurn.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LiftTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489978u, 0x10489974u, 0x10079a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x10079a40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10079a30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079a10u>>(type);
}

void LiftTurn::calc_() { botw::abi::tail_call<void>(0x024384e0u, this); }
void LiftTurn::leave_() { botw::abi::tail_call<void>(0x02438dfcu, this); }
void LiftTurn::loadParams_() { botw::abi::tail_call<void>(0x0243800cu, this); }

void LiftTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02438238u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10079a64u), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x022e5728, &LiftTurn::enter_);
BOTW_EXPORT(0x022e5778, &LiftTurn::calc_);
BOTW_EXPORT(0x022e577c, &LiftTurn::leave_);
BOTW_EXPORT(0x022e5780, &LiftTurn::loadParams_);
BOTW_EXPORT(0x022e5890, &LiftTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022e56bc, &constructActionWithPad<LiftTurn, 0x10079a7cu, 0x02437f54u, 0x50u>);

} // namespace uking::action
