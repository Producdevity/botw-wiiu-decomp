// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BirdEscape : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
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
    BOTW_PAD(0x44, 0x08);
    sead::Vector3f mStartPos{};
    sead::Vector3f mStartDir{};
    sead::Vector3f mSideDir{};
    sead::Vector3f mEscapeDir{};
    be<f32> mTargetHeight{};
    be<f32> mTargetWidth{};
    be<f32> mMoveSpeed{};
    be<f32> mField88{};
    be<f32> mField8c{};
    BOTW_PAD(0x90, 0x04);
    be<f32> mField94{};
    be<f32> mField98{};
    BOTW_PAD(0x9c, 0x04);
    be<f32> mFieldA0{};
    be<f32> mFieldA4{};
    be<f32> mFieldA8{};
    be<f32> mTakeOffRate0{};
    be<f32> mTakeOffRate1{};
    be<f32> mTakeOffRate2{};
    be<f32> mTakeOffRate3{};
    be<f32> mFieldBC{};
    be<u8> mNeedTurnBack{};
    BOTW_PAD(0xc1, 0x03);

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
        BOTW_CHECK_OFFSET(BirdEscape, mStartPos, 0x4c);
        BOTW_CHECK_OFFSET(BirdEscape, mStartDir, 0x58);
        BOTW_CHECK_OFFSET(BirdEscape, mSideDir, 0x64);
        BOTW_CHECK_OFFSET(BirdEscape, mEscapeDir, 0x70);
        BOTW_CHECK_OFFSET(BirdEscape, mTargetHeight, 0x7c);
        BOTW_CHECK_OFFSET(BirdEscape, mTargetWidth, 0x80);
        BOTW_CHECK_OFFSET(BirdEscape, mMoveSpeed, 0x84);
        BOTW_CHECK_OFFSET(BirdEscape, mTakeOffRate0, 0xac);
        BOTW_CHECK_OFFSET(BirdEscape, mNeedTurnBack, 0xc0);
    }
};
BOTW_CHECK_SIZE(BirdEscape, 0xc4);

} // namespace uking::action
