// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MotorcycleRiddenByPlayer : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    bool hasUpdateForPreDeleteCb();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mCrashVelocityThreshold_s{};
    gptr<const be<f32>> mRideOnDelayFrames_s{};
    gptr<const be<f32>> mFallThresholdForThrowOff_s{};
    gptr<const be<f32>> mCrashVelocityDeltaThreshold_s{};
    gptr<const be<f32>> mChargeVelocityThreshold_s{};
    gptr<const be<f32>> mDriftCutGrassRange_s{};
    gptr<const be<f32>> mDriftCutGrassIntensity_s{};
    gptr<const be<f32>> mCutLowTreeVelocityThreshold_s{};
    gptr<const be<f32>> mCutLowTreeVelocitySize_s{};
    gptr<const be<f32>> mTerrorVelocityThreshold1_s{};
    gptr<const be<f32>> mTerrorVelocityThreshold2_s{};
    gptr<const be<f32>> mTerrorVelocityThreshold3_s{};
    gptr<const be<f32>> mTerrorVelocityThreshold4_s{};
    gptr<const be<f32>> mTerrorRadius_s{};
    gptr<const be<f32>> mTerrorOffsetDistanceSec_s{};
    gptr<const be<f32>> mForbidSpinturnAngleRange_s{};
    gptr<const be<f32>> mPermitManualWheelieAngleRange_s{};
    gptr<const sead::Vector3f> mAttackChargeBoneOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mCrashVelocityThreshold_s, 0x10);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mRideOnDelayFrames_s, 0x14);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mFallThresholdForThrowOff_s, 0x18);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mCrashVelocityDeltaThreshold_s, 0x1c);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mChargeVelocityThreshold_s, 0x20);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mDriftCutGrassRange_s, 0x24);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mDriftCutGrassIntensity_s, 0x28);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mCutLowTreeVelocityThreshold_s, 0x2c);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mCutLowTreeVelocitySize_s, 0x30);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mTerrorVelocityThreshold1_s, 0x34);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mTerrorVelocityThreshold2_s, 0x38);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mTerrorVelocityThreshold3_s, 0x3c);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mTerrorVelocityThreshold4_s, 0x40);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mTerrorRadius_s, 0x44);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mTerrorOffsetDistanceSec_s, 0x48);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mForbidSpinturnAngleRange_s, 0x4c);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mPermitManualWheelieAngleRange_s, 0x50);
        BOTW_CHECK_OFFSET(MotorcycleRiddenByPlayer, mAttackChargeBoneOffset_s, 0x54);
    }
};
BOTW_CHECK_SIZE(MotorcycleRiddenByPlayer, 0x58);

} // namespace uking::action
