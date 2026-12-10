// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BowChildArrowRain : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mRainMax_s{};
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const be<f32>> mMoveHeight_s{};
    gptr<const be<f32>> mWaitTime_s{};
    gptr<const be<f32>> mMoveCountNum_s{};
    gptr<const be<f32>> mMoveRange_s{};
    gptr<const be<f32>> mMoveOffsetBase_s{};
    gptr<const be<f32>> mRotateRate_s{};
    gptr<const be<f32>> mRotateStepMax_s{};
    gptr<const be<f32>> mAngleToTarget_s{};
    gptr<const be<f32>> mTargetOffsetBase_s{};
    gptr<const be<f32>> mRainScale_s{};
    gptr<const be<f32>> mToTargetTime_s{};
    gptr<be<s32>> mID_d{};
    gptr<be<f32>> mXRotateAngle_d{};
    gptr<be<bool>> mIsIgnoreHightOffset_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mMoveTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mParentActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BowChildArrowRain, mRainMax_s, 0x10);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mMoveSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mMoveHeight_s, 0x18);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mWaitTime_s, 0x1c);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mMoveCountNum_s, 0x20);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mMoveRange_s, 0x24);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mMoveOffsetBase_s, 0x28);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mRotateRate_s, 0x2c);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mRotateStepMax_s, 0x30);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mAngleToTarget_s, 0x34);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mTargetOffsetBase_s, 0x38);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mRainScale_s, 0x3c);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mToTargetTime_s, 0x40);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mID_d, 0x44);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mXRotateAngle_d, 0x48);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mIsIgnoreHightOffset_d, 0x4c);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mTargetPos_d, 0x50);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mMoveTargetPos_d, 0x54);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mParentActor_d, 0x58);
    }
};
BOTW_CHECK_SIZE(BowChildArrowRain, 0x5c);

} // namespace uking::action
