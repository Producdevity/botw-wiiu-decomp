// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleRiddenByPlayer.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool MotorcycleRiddenByPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487070u, 0x10487074u, 0x1000f930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000f8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000f8c0u>>(type);
}

void MotorcycleRiddenByPlayer::loadParams_() {
    getStaticParam(&mCrashVelocityThreshold_s, "CrashVelocityThreshold");
    getStaticParam(&mRideOnDelayFrames_s, "RideOnDelayFrames");
    getStaticParam(&mFallThresholdForThrowOff_s, "FallThresholdForThrowOff");
    getStaticParam(&mCrashVelocityDeltaThreshold_s, "CrashVelocityDeltaThreshold");
    getStaticParam(&mChargeVelocityThreshold_s, "ChargeVelocityThreshold");
    getStaticParam(&mDriftCutGrassRange_s, "DriftCutGrassRange");
    getStaticParam(&mDriftCutGrassIntensity_s, "DriftCutGrassIntensity");
    getStaticParam(&mCutLowTreeVelocityThreshold_s, "CutLowTreeVelocityThreshold");
    getStaticParam(&mCutLowTreeVelocitySize_s, "CutLowTreeVelocitySize");
    getStaticParam(&mTerrorVelocityThreshold1_s, "TerrorVelocityThreshold1");
    getStaticParam(&mTerrorVelocityThreshold2_s, "TerrorVelocityThreshold2");
    getStaticParam(&mTerrorVelocityThreshold3_s, "TerrorVelocityThreshold3");
    getStaticParam(&mTerrorVelocityThreshold4_s, "TerrorVelocityThreshold4");
    getStaticParam(&mTerrorRadius_s, "TerrorRadius");
    getStaticParam(&mTerrorOffsetDistanceSec_s, "TerrorOffsetDistanceSec");
    getStaticParam(&mForbidSpinturnAngleRange_s, "ForbidSpinturnAngleRange");
    getStaticParam(&mPermitManualWheelieAngleRange_s, "PermitManualWheelieAngleRange");
    getStaticParam(&mAttackChargeBoneOffset_s, "AttackChargeBoneOffset");
}

bool MotorcycleRiddenByPlayer::hasUpdateForPreDeleteCb() { return true; }

bool MotorcycleRiddenByPlayer::init_(sead::Heap* heap) {
    botw::abi::call<void>(0x03177824u, detail::fieldPtr(this, 0x68), heap);
    return true;
}

BOTW_EXPORT(0x02083e2c, &MotorcycleRiddenByPlayer::init_);
BOTW_EXPORT(0x02086248, &MotorcycleRiddenByPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02085c14, &MotorcycleRiddenByPlayer::loadParams_);

BOTW_EXPORT(0x0208634c, &MotorcycleRiddenByPlayer::hasUpdateForPreDeleteCb);

} // namespace uking::action
