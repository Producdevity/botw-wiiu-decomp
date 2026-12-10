// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLiftWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LiftWalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048997cu, 0x10489980u, 0x10079be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x10079bd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10079bc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079bb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079ba4u>>(type);
}

void LiftWalk::calc_() { botw::abi::tail_call<void>(0x022f90a4u, this); }
void LiftWalk::leave_() { botw::abi::tail_call<void>(0x022fa2f8u, this); }
void LiftWalk::loadParams_() { botw::abi::tail_call<void>(0x022f9758u, this); }

void LiftWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022f89fcu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10079bf8u), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x022e5a98, &LiftWalk::enter_);
BOTW_EXPORT(0x022e5ae8, &LiftWalk::calc_);
BOTW_EXPORT(0x022e5aec, &LiftWalk::leave_);
BOTW_EXPORT(0x022e5af0, &LiftWalk::loadParams_);
BOTW_EXPORT(0x022e5ba0, &LiftWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022e5a2c, &constructActionWithPad<LiftWalk, 0x10079c08u, 0x022f88ccu, 0x80u>);

} // namespace uking::action
