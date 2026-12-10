// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTargetCircleGuardWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool TargetCircleGuardWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aba4u, 0x1048aba8u, 0x100afe14u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892e0u, 0x104892e4u, 0x100afe04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100afdf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100afde4u>>(type);
}

bool TargetCircleGuardWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0241e5b8u, this, heap);
}
void TargetCircleGuardWalk::calc_() { botw::abi::tail_call<void>(0x0241e7d0u, this); }
void TargetCircleGuardWalk::leave_() { botw::abi::tail_call<void>(0x0241ef84u, this); }
void TargetCircleGuardWalk::loadParams_() { botw::abi::tail_call<void>(0x0241ef88u, this); }

void TargetCircleGuardWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0241e5c0u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100afe28u), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0241e29c, &TargetCircleGuardWalk::enter_);
BOTW_EXPORT(0x0241e298, &TargetCircleGuardWalk::init_);
BOTW_EXPORT(0x0241e2ec, &TargetCircleGuardWalk::calc_);
BOTW_EXPORT(0x0241e2f0, &TargetCircleGuardWalk::leave_);
BOTW_EXPORT(0x0241e2f4, &TargetCircleGuardWalk::loadParams_);
BOTW_EXPORT(0x0241e3a4, &TargetCircleGuardWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0241e234,
            &constructActionWithPad<TargetCircleGuardWalk, 0x100afe38u, 0x0241e4fcu, 0x4cu>);

} // namespace uking::action
