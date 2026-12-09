// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveToTargetInWataer.h"

namespace uking::action {

void FreeMoveToTargetInWataer::loadParams_() {
    botw::abi::call<void>(0x0222f33cu, this); // uking::action::FreeMoveToTarget::loadParams_
    getStaticParam(&mAllowMoveWaterDepth_s, "AllowMoveWaterDepth");
    getStaticParam(&mForceTurnLimitSpeedStream_s, "ForceTurnLimitSpeedStream");
    getStaticParam(&mIsForceTurnAgainstStream_s, "IsForceTurnAgainstStream");
    getStaticParam(&mForceUseFrontDir_s, "ForceUseFrontDir");
}

bool FreeMoveToTargetInWataer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882b0u, 0x104882acu, 0x1005cb88u>,
        sead::RuntimeTypeInfo::TypeNode<0x104882a8u, 0x104882a4u, 0x1005cb78u>,
        sead::RuntimeTypeInfo::TypeNode<0x104882a0u, 0x1048829cu, 0x1005cb68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005cb58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005cb48u>>(type);
}

BOTW_EXPORT(0x0222fcdc, &FreeMoveToTargetInWataer::loadParams_);

BOTW_EXPORT(0x0222fbbc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0222f1a4u>);
BOTW_EXPORT(0x02230890, &FreeMoveToTargetInWataer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
