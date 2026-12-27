// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BowChildArrowRain : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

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
    be<s32> mState5c{};
    be<f32> mField60{};
    be<f32> mField64{};
    be<f32> mField68{};
    be<f32> mRand6c{};
    be<f32> mRand70{};
    be<u8> mFlag74{};
    be<u8> mFlag75{};
    be<u8> mFlag76{};
    BOTW_PAD(0x77, 0x05);
    be<s32> mId7c{};
    BOTW_PAD(0x80, 0x24);
    be<s32> mArrA4[5]{};
    BOTW_PAD(0xb8, 0x0c);
    sead::Vector3f mPosC4{};
    BOTW_PAD(0xd0, 0x3c0);
    be<f32> mOpenTimer{};
    be<f32> mOpenTime{};
    be<f32> mOpenTimerStep{};
    be<f32> mTimer49c{};
    be<f32> mTimer4a0{};
    be<f32> mField4a4{};
    u8 mBytePairs4a8[48]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BowChildArrowRain, mOpenTimer, 0x490);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mOpenTime, 0x494);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mOpenTimerStep, 0x498);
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
        BOTW_CHECK_OFFSET(BowChildArrowRain, mState5c, 0x5c);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mField60, 0x60);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mField64, 0x64);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mField68, 0x68);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mRand6c, 0x6c);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mRand70, 0x70);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mFlag74, 0x74);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mId7c, 0x7c);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mArrA4, 0xa4);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mPosC4, 0xc4);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mTimer49c, 0x49c);
        BOTW_CHECK_OFFSET(BowChildArrowRain, mBytePairs4a8, 0x4a8);
    }
};
BOTW_CHECK_SIZE(BowChildArrowRain, 0x4d8);

} // namespace uking::action
