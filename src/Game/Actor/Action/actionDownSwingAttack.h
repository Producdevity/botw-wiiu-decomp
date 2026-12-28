// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DownSwingAttack : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mStopSpeedRatio_s{};
    gptr<const be<f32>> mStopRotSpeedRatio_s{};
    gptr<const be<f32>> mJustAvoidCheckLength_s{};
    gptr<const be<f32>> mJustAvoidCheckAngle_s{};
    gptr<const be<s32>> mLoopTime_s{};
    gptr<const be<s32>> mLoopTimeRand_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<bool>> mIsSpecialAttack_s{};
    gptr<const be<f32>> mSpecialAttackRadius_s{};
    gptr<const be<f32>> mSpineControlOffsetY_s{};
    BOTW_PAD(0x40, 0x54);
    be<f32> mTimer{};
    BOTW_PAD(0x98, 0x08);
    u8 mFlagA0{};
    u8 mFlagA1{};
    u8 mFlagA2{};
    u8 mPadA3{};
    BOTW_PAD(0xa4, 0x0c);
    be<u32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DownSwingAttack, mRotSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(DownSwingAttack, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(DownSwingAttack, mIsSpecialAttack_s, 0x34);
        BOTW_CHECK_OFFSET(DownSwingAttack, mSpineControlOffsetY_s, 0x3c);
        BOTW_CHECK_OFFSET(DownSwingAttack, mTimer, 0x94);
        BOTW_CHECK_OFFSET(DownSwingAttack, mFlagA0, 0xa0);
        BOTW_CHECK_OFFSET(DownSwingAttack, mFlagA1, 0xa1);
        BOTW_CHECK_OFFSET(DownSwingAttack, mFlagA2, 0xa2);
        BOTW_CHECK_OFFSET(DownSwingAttack, mState, 0xb0);
    }
};
BOTW_CHECK_SIZE(DownSwingAttack, 0xb4);

} // namespace uking::action
