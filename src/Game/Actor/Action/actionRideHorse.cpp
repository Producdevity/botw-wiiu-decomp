// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRideHorse.h"

namespace uking::action {

bool RideHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a35cu, 0x1048a358u, 0x10096450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096420u>>(type);
}

bool RideHorse::init_(sead::Heap* heap) { return true; }

void RideHorse::loadParams_() {
    getStaticParam(&mJumpHeightOffset_s, "JumpHeightOffset");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mFarRotSpeed_s, "FarRotSpeed");
    getStaticParam(&mNearRotSpeed_s, "NearRotSpeed");
    getStaticParam(&mRideRotSpeed_s, "RideRotSpeed");
    getStaticParam(&mLoopASInterpolateTime_s, "LoopASInterpolateTime");
    getStaticParam(&mPredictedRidePosOffset_s, "PredictedRidePosOffset");
    getStaticParam(&mPreRideSklRootOffset_s, "PreRideSklRootOffset");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x0238d3fc, &RideHorse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0238aff8, &RideHorse::init_);
BOTW_EXPORT(0x0238ce50, &RideHorse::loadParams_);

} // namespace uking::action
