// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelRecognizeTarget : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mAttensionStartPoint_s{};
    gptr<const be<s32>> mObserveEndPoint_s{};
    gptr<const be<s32>> mDrawnWeaponPoint_s{};
    gptr<const be<s32>> mWeaponAimPoint_s{};
    gptr<const be<s32>> mAttackPoint_s{};
    gptr<const be<s32>> mDashPoint_s{};
    gptr<const be<s32>> mAppPoint_s{};
    gptr<const be<s32>> mHorseRidePoint_s{};
    gptr<const be<s32>> mDamagePoint_s{};
    gptr<const be<s32>> mTrickedMaskPoint_s{};
    gptr<const be<s32>> mBombPoint_s{};
    gptr<const be<s32>> mAimPoint_s{};
    gptr<const be<s32>> mNearDistPoint_s{};
    gptr<const be<s32>> mMiddleDistPoint_s{};
    gptr<const be<s32>> mTiredTime_s{};
    gptr<const be<s32>> mTiredPoint_s{};
    gptr<const be<s32>> mForceBattleStartTime_s{};
    gptr<const be<f32>> mNearDistance_s{};
    gptr<const be<f32>> mFarDistance_s{};
    gptr<const be<f32>> mAimAngle_s{};
    gptr<const be<bool>> mIsNearCreate_m{};
    gptr<be<s32>> mLynelAIFlags_a{};
    gptr<be<s32>> mLynelAreaAlarmPoint_a{};
    be<s32> mAlarmPoint{};
    u8 mHasAlarmTarget{};
    BOTW_PAD(0x81, 0x03);
    be<f32> mTimer84{};
    be<f32> mTimer88{};
    be<f32> mTiredTimer{};
    be<f32> mTimer90{};
    be<f32> mForceBattleTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mAttensionStartPoint_s, 0x20);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mObserveEndPoint_s, 0x24);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mDrawnWeaponPoint_s, 0x28);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mWeaponAimPoint_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mAttackPoint_s, 0x30);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mDashPoint_s, 0x34);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mAppPoint_s, 0x38);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mHorseRidePoint_s, 0x3c);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mDamagePoint_s, 0x40);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mTrickedMaskPoint_s, 0x44);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mBombPoint_s, 0x48);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mAimPoint_s, 0x4c);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mNearDistPoint_s, 0x50);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mMiddleDistPoint_s, 0x54);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mTiredTime_s, 0x58);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mTiredPoint_s, 0x5c);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mForceBattleStartTime_s, 0x60);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mNearDistance_s, 0x64);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mFarDistance_s, 0x68);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mAimAngle_s, 0x6c);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mIsNearCreate_m, 0x70);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mLynelAIFlags_a, 0x74);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mLynelAreaAlarmPoint_a, 0x78);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mAlarmPoint, 0x7c);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mHasAlarmTarget, 0x80);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mTimer84, 0x84);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mTimer88, 0x88);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mTiredTimer, 0x8c);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mTimer90, 0x90);
        BOTW_CHECK_OFFSET(LynelRecognizeTarget, mForceBattleTimer, 0x94);
    }
};
BOTW_CHECK_SIZE(LynelRecognizeTarget, 0x98);

} // namespace uking::ai
