// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRideHorse.h"

#include "Game/Actor/Action/actionCommon.h"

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

void RideHorse::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x2c);
        if (res_3 != 0) {
            return;
        }
        botw::abi::call<void>(0x0238cc60u, this);
        return;
    } else {
        botw::abi::call<void>(0x0344bafcu, res_1);
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        u32 res_5 = detail::vcallAt<u32>(this, 0xc, 0x2c);
        if (res_5 != 0) {
            return;
        }
        botw::abi::call<void>(0x0238cc60u, this);
        return;
    }
}

BOTW_EXPORT(0x0238cde4, &RideHorse::leave_);
BOTW_EXPORT(0x0238d3fc, &RideHorse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0238aff8, &RideHorse::init_);
BOTW_EXPORT(0x0238ce50, &RideHorse::loadParams_);

} // namespace uking::action
