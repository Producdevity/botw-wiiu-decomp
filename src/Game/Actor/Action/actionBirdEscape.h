// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BirdEscape : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mMoveSpeedMax_s{};
    gptr<const be<f32>> mMoveSpeedMin_s{};
    gptr<const be<f32>> mTurnSpeed_s{};
    gptr<const be<f32>> mInterpolateFrameForMaxSpeed_s{};
    gptr<const be<f32>> mTargetEscapeWidthMax_s{};
    gptr<const be<f32>> mTargetEscapeWidthMin_s{};
    gptr<const be<f32>> mTargetHeightMax_s{};
    gptr<const be<f32>> mTargetHeightMin_s{};
    gptr<const be<f32>> mTargetTurnAngle_s{};
    gptr<const be<f32>> mContinueEscapeDistanceXZ_s{};
    gptr<const be<f32>> mAdditionalWidth_s{};
    gptr<const be<f32>> mTargetUpperAngle_s{};
    gptr<const be<f32>> mStartReduceHeightRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BirdEscape, mMoveSpeedMax_s, 0x10);
        BOTW_CHECK_OFFSET(BirdEscape, mMoveSpeedMin_s, 0x14);
        BOTW_CHECK_OFFSET(BirdEscape, mTurnSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(BirdEscape, mInterpolateFrameForMaxSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(BirdEscape, mTargetEscapeWidthMax_s, 0x20);
        BOTW_CHECK_OFFSET(BirdEscape, mTargetEscapeWidthMin_s, 0x24);
        BOTW_CHECK_OFFSET(BirdEscape, mTargetHeightMax_s, 0x28);
        BOTW_CHECK_OFFSET(BirdEscape, mTargetHeightMin_s, 0x2c);
        BOTW_CHECK_OFFSET(BirdEscape, mTargetTurnAngle_s, 0x30);
        BOTW_CHECK_OFFSET(BirdEscape, mContinueEscapeDistanceXZ_s, 0x34);
        BOTW_CHECK_OFFSET(BirdEscape, mAdditionalWidth_s, 0x38);
        BOTW_CHECK_OFFSET(BirdEscape, mTargetUpperAngle_s, 0x3c);
        BOTW_CHECK_OFFSET(BirdEscape, mStartReduceHeightRate_s, 0x40);
    }
};
BOTW_CHECK_SIZE(BirdEscape, 0x44);

} // namespace uking::action
