// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniRollingAttackMove : public ksys::act::ai::Ai {
  public:
    static GuardianMiniRollingAttackMove* construct(GuardianMiniRollingAttackMove* self,
                                                    const InitArg* arg);
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x84]{};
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
    BOTW_PAD(0x10c, 0xb0);
    u8 mSub1BC[0x14]{};
    u8 mSub1D0[0x4]{};
    BOTW_PAD(0x1d4, 0x48);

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
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mSub1BC, 0x1bc);
        BOTW_CHECK_OFFSET(GuardianMiniRollingAttackMove, mSub1D0, 0x1d0);
    }
};
BOTW_CHECK_SIZE(GuardianMiniRollingAttackMove, 0x21c);

} // namespace uking::ai
