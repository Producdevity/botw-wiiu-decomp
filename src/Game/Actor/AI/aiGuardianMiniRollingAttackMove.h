// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiEnemyRangeKeepMove.h"

namespace uking::ai {

class GuardianMiniRollingAttackMove : public EnemyRangeKeepMove {
  public:
    static GuardianMiniRollingAttackMove* construct(GuardianMiniRollingAttackMove* self,
                                                    const InitArg* arg);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mRootNodeName_s{};
    sead::SafeString mAttackNodeName_s{};
    sead::SafeString mAttackASName_s{};
    gptr<const be<s32>> mRollingNumMin_s{};
    gptr<const be<s32>> mRollingNumMax_s{};
    gptr<const be<s32>> mRollingWaitTime_s{};
    gptr<const be<s32>> mRollingIntervalTime_s{};
    gptr<const be<s32>> mStopRollingNum_s{};
    gptr<const be<f32>> mJustAvoidSideDist_s{};
    gptr<const be<f32>> mJustAvoidBackDist_s{};
    gptr<const be<f32>> mJustAvoidAngle_s{};
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mBackWalkRotSpeedRatio_s{};
    gptr<const be<f32>> mRushRotSpeedRatio_s{};
    gptr<const be<s32>> mAttackType_s{};
    gptr<const be<s32>> mBackWalkMinTime_s{};
    gptr<const be<s32>> mBackWalkRollingStartTime_s{};
    gptr<const be<f32>> mBackWalkDist_s{};
    gptr<const be<s32>> mRushAttackImpulse_s{};
    gptr<const be<s32>> mRollingStopTime_s{};
    gptr<const be<bool>> mIsValidChanceTime_s{};
    gptr<const be<s32>> mCrashDamage_s{};
    gptr<const be<s32>> mBreakPillarTime_s{};
    be<f32> mWaitTimerCur{};
    be<f32> mWaitTimerPrev{};
    be<f32> mWaitTimerStep{};
    be<f32> mBackWalkMinTimerCur{};
    be<f32> mBackWalkMinTimerPrev{};
    be<f32> mBackWalkMinTimerStep{};
    be<f32> mBackWalkRollStartTimerCur{};
    be<f32> mBackWalkRollStartTimerPrev{};
    be<f32> mBackWalkRollStartTimerStep{};
    be<f32> mRollTimerCur{};
    be<f32> mRollTimerPrev{};
    be<f32> mRollTimerStep{};
    be<f32> mWeaponCheckTimerCur{};
    be<f32> mWeaponCheckTimerPrev{};
    be<f32> mWeaponCheckTimerStep{};
    be<f32> mRushTimerCur{};
    be<f32> mRushTimerPrev{};
    be<f32> mRushTimerStep{};
    u8 mRollCount{};
    u8 mRollTarget{};
    u8 mHasRollingChance{};
    u8 mPad157{};
    sead::Vector3f mBackWalkStartPos{};
    sead::Vector3f mRushTargetPos{};
    be<f32> mBackWalkRotSpeedRatioCur{};
    be<f32> mBackWalkRotSpeedRatioAccel{};
    be<f32> mRushRotSpeedRatioCur{};
    gptr<void> mRotatorMsg{};
    u8 mSub180[0x1c]{};
    u8 mFlag19C{};
    BOTW_PAD(0x19d, 0x03);
    be<u32> mSub1A0Vtbl{};
    BOTW_PAD(0x1a4, 0x10);
    u8 mFlag1B4{};
    BOTW_PAD(0x1b5, 0x07);
    u8 mSub1BC[0x10]{};
    u8 mFlag1CC{};
    u8 mFlag1CD{};
    BOTW_PAD(0x1ce, 0x02);
    u8 mSub1D0[0x18]{};
    u8 mSub1E8[0x18]{};
    u8 mSub200[0x18]{};
    u8 mFlag218{};
    BOTW_PAD(0x219, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRootNodeName_s, 0xa4);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mAttackNodeName_s, 0xac);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mAttackASName_s, 0xb4);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRollingNumMin_s, 0xbc);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRollingNumMax_s, 0xc0);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRollingWaitTime_s, 0xc4);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRollingIntervalTime_s, 0xc8);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mStopRollingNum_s, 0xcc);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mJustAvoidSideDist_s, 0xd0);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mJustAvoidBackDist_s, 0xd4);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mJustAvoidAngle_s, 0xd8);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRotSpeed_s, 0xdc);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBackWalkRotSpeedRatio_s, 0xe0);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRushRotSpeedRatio_s, 0xe4);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mAttackType_s, 0xe8);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBackWalkMinTime_s, 0xec);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBackWalkRollingStartTime_s, 0xf0);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBackWalkDist_s, 0xf4);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRushAttackImpulse_s, 0xf8);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRollingStopTime_s, 0xfc);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mIsValidChanceTime_s, 0x100);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mCrashDamage_s, 0x104);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBreakPillarTime_s, 0x108);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mWaitTimerCur, 0x10c);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBackWalkMinTimerCur, 0x118);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBackWalkRollStartTimerCur, 0x124);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRollTimerCur, 0x130);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mWeaponCheckTimerCur, 0x13c);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRushTimerCur, 0x148);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRollCount, 0x154);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBackWalkStartPos, 0x158);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRushTargetPos, 0x164);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBackWalkRotSpeedRatioCur, 0x170);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mBackWalkRotSpeedRatioAccel, 0x174);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRushRotSpeedRatioCur, 0x178);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mRotatorMsg, 0x17c);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mSub1BC, 0x1bc);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mFlag1CC, 0x1cc);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mFlag1CD, 0x1cd);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mSub1D0, 0x1d0);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mSub200, 0x200);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mFlag218, 0x218);
    }
};
BOTW_CHECK_SIZE(GuardianMiniRollingAttackMove, 0x21c);

} // namespace uking::ai
