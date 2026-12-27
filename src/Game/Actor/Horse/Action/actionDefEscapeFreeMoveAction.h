// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DefEscapeFreeMoveAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRunAwaySpeed_s{};
    gptr<const be<f32>> mRunAwayAngleSpeed_s{};
    gptr<const be<f32>> mRunAwayDistanceMax_s{};
    gptr<const be<f32>> mRunAwayDistanceMin_s{};
    gptr<const be<f32>> mRunAwayHeightOffset_s{};
    gptr<const be<f32>> mAllowRandAngleVertical_s{};
    gptr<const be<f32>> mAllowRandAngleHorizontal_s{};
    gptr<const be<bool>> mInWater_s{};
    gptr<const be<bool>> mIsSnake_s{};
    sead::SafeString mASKeyName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    sead::Vector3f mStartPos{};
    sead::Vector3f mTargetPos{};
    sead::Vector3f mMoveDir{};
    be<f32> mRetryTimer{};
    be<f32> mRetryDuration{};
    be<f32> mRetryScale{};
    be<u32> mSnakePhase{};
    be<u32> mPrevMoveMode{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwaySpeed_s, 0x10);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwayAngleSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwayDistanceMax_s, 0x18);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwayDistanceMin_s, 0x1c);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRunAwayHeightOffset_s, 0x20);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mAllowRandAngleVertical_s, 0x24);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mAllowRandAngleHorizontal_s, 0x28);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mInWater_s, 0x2c);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mIsSnake_s, 0x30);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mASKeyName_s, 0x34);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mStartPos, 0x40);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mTargetPos, 0x4c);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mMoveDir, 0x58);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRetryTimer, 0x64);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRetryDuration, 0x68);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mRetryScale, 0x6c);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mSnakePhase, 0x70);
        BOTW_CHECK_OFFSET(DefEscapeFreeMoveAction, mPrevMoveMode, 0x74);
    }
};
BOTW_CHECK_SIZE(DefEscapeFreeMoveAction, 0x78);

} // namespace uking::action
