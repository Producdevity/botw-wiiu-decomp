// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveToTarget.h"

namespace uking::action {

void FreeMoveToTarget::loadParams_() {
    botw::abi::call<void>(0x0222aadcu, this); // uking::action::FreeMove::loadParams_
    getStaticParam(&mTargetUpdateInterval_s, "TargetUpdateInterval");
    getStaticParam(&mFinishRadius_s, "FinishRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool FreeMoveToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882a8u, 0x104882a4u, 0x1005c9b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104882a0u, 0x1048829cu, 0x1005c9a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005c990u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005c980u>>(type);
}

BOTW_EXPORT(0x0222f33c, &FreeMoveToTarget::loadParams_);

BOTW_EXPORT(0x0222f1a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0222a804u>);
BOTW_EXPORT(0x0222f970, &FreeMoveToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
