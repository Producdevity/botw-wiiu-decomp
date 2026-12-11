// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelAttackThroughMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<s32>> mSideOffsetDirType_s{};
    gptr<const be<s32>> mCliffFailTime_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mSideOffset_s{};
    gptr<const be<f32>> mThroughDist_s{};
    gptr<const be<f32>> mAcceptableRadius_s{};
    gptr<const be<f32>> mFrontAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mStartPosX{};
    be<f32> mStartPosY{};
    be<f32> mStartPosZ{};
    u8 mPad4c[0x10]{};
    be<s32> mCliffTimer{};
    be<s32> mCliffTimerMax{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mSideOffsetDirType_s, 0x20);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mCliffFailTime_s, 0x24);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mWeaponIdx_s, 0x28);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mSideOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mThroughDist_s, 0x30);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mAcceptableRadius_s, 0x34);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mFrontAngle_s, 0x38);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mStartPosX, 0x40);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mCliffTimer, 0x5c);
        BOTW_CHECK_OFFSET(LynelAttackThroughMove, mCliffTimerMax, 0x60);
    }
};
BOTW_CHECK_SIZE(LynelAttackThroughMove, 0x64);

} // namespace uking::ai
