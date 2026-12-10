// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNeckOnlyRotateDynPosBasic.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkNeckOnlyRotateDynPosBasic::loadParams_() { getDynamicParam(&mTargetPos_d, "TargetPos"); }

bool ForkNeckOnlyRotateDynPosBasic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c60u, 0x10488c64u, 0x100564a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056488u>>(type);
}

void ForkNeckOnlyRotateDynPosBasic::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void ForkNeckOnlyRotateDynPosBasic::calc_() {
    botw::abi::tail_call<void>(0x029506c0u, detail::ptrOf(mActor), detail::ptrOf(mTargetPos_d));
}

void ForkNeckOnlyRotateDynPosBasic::leave_() {
    botw::abi::tail_call<void>(0x0295083cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02214898, &ForkNeckOnlyRotateDynPosBasic::enter_);
BOTW_EXPORT(0x022148a8, &ForkNeckOnlyRotateDynPosBasic::calc_);
BOTW_EXPORT(0x022148b4, &ForkNeckOnlyRotateDynPosBasic::leave_);
BOTW_EXPORT(0x022147d0, &constructAction<ForkNeckOnlyRotateDynPosBasic, 0x100564ccu>);
BOTW_EXPORT(0x0221483c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022148bc, &ForkNeckOnlyRotateDynPosBasic::loadParams_);
BOTW_EXPORT(0x02214cec, &ForkNeckOnlyRotateDynPosBasic::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
