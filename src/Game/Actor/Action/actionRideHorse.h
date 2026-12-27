// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RideHorse : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mJumpHeightOffset_s{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mFarRotSpeed_s{};
    gptr<const be<f32>> mNearRotSpeed_s{};
    gptr<const be<f32>> mRideRotSpeed_s{};
    gptr<const be<f32>> mLoopASInterpolateTime_s{};
    gptr<const sead::Vector3f> mPredictedRidePosOffset_s{};
    gptr<const sead::Vector3f> mPreRideSklRootOffset_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RideHorse, mJumpHeightOffset_s, 0x10);
        BOTW_CHECK_OFFSET(RideHorse, mMaxSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(RideHorse, mFarRotSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(RideHorse, mNearRotSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(RideHorse, mRideRotSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(RideHorse, mLoopASInterpolateTime_s, 0x24);
        BOTW_CHECK_OFFSET(RideHorse, mPredictedRidePosOffset_s, 0x28);
        BOTW_CHECK_OFFSET(RideHorse, mPreRideSklRootOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(RideHorse, mTargetActor_d, 0x30);
    }
};
BOTW_CHECK_SIZE(RideHorse, 0x34);

} // namespace uking::action
