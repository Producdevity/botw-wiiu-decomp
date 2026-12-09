// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgStepMove.h"

namespace uking::action {

void ForkASTrgStepMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool ForkASTrgStepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488964u, 0x10488960u, 0x1004e9dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004e9ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004e9bcu>>(type);
}

BOTW_EXPORT(0x021f3310, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f3b10, &ForkASTrgStepMove::loadParams_);
BOTW_EXPORT(0x021f3fdc, &ForkASTrgStepMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
