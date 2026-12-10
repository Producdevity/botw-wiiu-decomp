// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSlipAndStop.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkSlipAndStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488dccu, 0x10488dd0u, 0x10059788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10059778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10059768u>>(type);
}

bool ForkSlipAndStop::init_(sead::Heap* heap) { return true; }

void ForkSlipAndStop::leave_() {}

void ForkSlipAndStop::loadParams_() {
    getStaticParam(&mPosReduceRatioForSlip_s, "PosReduceRatioForSlip");
    getStaticParam(&mAngReduceRatioForSlip_s, "AngReduceRatioForSlip");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mUseLineCheck_s, "UseLineCheck");
}

void ForkSlipAndStop::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0221fecc, &ForkSlipAndStop::enter_);
BOTW_EXPORT(0x022201e8, &ForkSlipAndStop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0221fe70, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221fec4, &ForkSlipAndStop::init_);
BOTW_EXPORT(0x0222001c, &ForkSlipAndStop::leave_);
BOTW_EXPORT(0x02220020, &ForkSlipAndStop::loadParams_);

BOTW_EXPORT(0x0221fddc, &constructAction<ForkSlipAndStop, 0x10059800u>);

} // namespace uking::action
