// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSetJustAvoid.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkSetJustAvoid::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidAngleL_s, "JustAvoidAngleL");
    getStaticParam(&mJustAvoidAngleR_s, "JustAvoidAngleR");
    getStaticParam(&mJustAvoidDistFar_s, "JustAvoidDistFar");
    getStaticParam(&mJustAvoidDistNear_s, "JustAvoidDistNear");
    getStaticParam(&mIsAddRangeToFar_s, "IsAddRangeToFar");
    getStaticParam(&mIsAddRangeToNear_s, "IsAddRangeToNear");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mSeqBank_s, "SeqBank");
}

bool ForkSetJustAvoid::init_(sead::Heap* heap) { return true; }

void ForkSetJustAvoid::leave_() {}

bool ForkSetJustAvoid::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488db0u, 0x10488dacu, 0x10059088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10059078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10059068u>>(type);
}

void ForkSetJustAvoid::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0221dd64, &ForkSetJustAvoid::enter_);
BOTW_EXPORT(0x0221e060, &ForkSetJustAvoid::loadParams_);

BOTW_EXPORT(0x0221dc64, &constructAction<ForkSetJustAvoid, 0x100591a4u>);
BOTW_EXPORT(0x0221dd08, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221dd5c, &ForkSetJustAvoid::init_);
BOTW_EXPORT(0x0221e05c, &ForkSetJustAvoid::leave_);
BOTW_EXPORT(0x0221e658, &ForkSetJustAvoid::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
