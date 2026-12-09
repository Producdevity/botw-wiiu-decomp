// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenSpeedBackWalk.h"

namespace uking::action {

void AnmDrivenSpeedBackWalk::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotAddRatio_s, "RotAddRatio");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnmDrivenSpeedBackWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048756cu, 0x10487568u, 0x100199e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100199d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100199c0u>>(type);
}

BOTW_EXPORT(0x020d1170, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020d1ebc, &AnmDrivenSpeedBackWalk::loadParams_);
BOTW_EXPORT(0x020d23a8, &AnmDrivenSpeedBackWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
