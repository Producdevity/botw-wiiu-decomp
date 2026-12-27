// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LastBossBeamAttackRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mAttackPowerForPlayer_s{};
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mAddAttackPower_s{};
    gptr<const be<f32>> mWaitTime_s{};
    gptr<const be<f32>> mKeepDistance_s{};
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const be<f32>> mInitSpeed_s{};
    gptr<const be<f32>> mAccel_s{};
    gptr<const be<f32>> mKeepDistanceRand_s{};
    gptr<const be<f32>> mRandKeepFrame_s{};
    gptr<const be<f32>> mBrakeStartFrame_s{};
    gptr<const be<f32>> mMoveYSpeed_s{};
    gptr<const be<bool>> mIsMove_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mIsCreateGuardEffect_s{};
    gptr<const sead::Vector3f> mReflectOffset_s{};
    be<f32> mWaitTimerA{};
    be<f32> mWaitTimerB{};
    be<f32> mWaitTimerC{};
    be<f32> mSpeedA{};
    be<f32> mSpeedB{};
    u8 mPad78[4]{};
    be<u8> mFlag7c{};
    u8 mPad7d[3]{};
    be<f32> mStartPosX{};
    be<f32> mStartPosY{};
    be<f32> mStartPosZ{};
    be<f32> mVelA{};
    be<f32> mVelB{};
    be<f32> mRandTimerA{};
    be<f32> mRandTimerB{};
    be<f32> mRandTimerC{};
    be<f32> mBrakeTimerA{};
    be<f32> mBrakeTimerB{};
    be<f32> mBrakeTimerC{};
    u8 mPadAc[0x24]{};
    be<s16> mBoneIdxA{};
    be<s16> mBoneIdxB{};
    be<u32> mBoneSubD4{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mAttackPowerForPlayer_s, 0x20);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mAttackPower_s, 0x24);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mAtMinDamage_s, 0x28);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mAddAttackPower_s, 0x2c);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mWaitTime_s, 0x30);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mKeepDistance_s, 0x34);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mMoveSpeed_s, 0x38);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mInitSpeed_s, 0x3c);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mAccel_s, 0x40);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mKeepDistanceRand_s, 0x44);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mRandKeepFrame_s, 0x48);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mBrakeStartFrame_s, 0x4c);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mMoveYSpeed_s, 0x50);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mIsMove_s, 0x54);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mIsChangeable_s, 0x58);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mIsCreateGuardEffect_s, 0x5c);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mReflectOffset_s, 0x60);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mWaitTimerA, 0x64);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mFlag7c, 0x7c);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mStartPosX, 0x80);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mBrakeTimerC, 0xa8);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mBoneIdxA, 0xd0);
        BOTW_CHECK_OFFSET(LastBossBeamAttackRoot, mBoneSubD4, 0xd4);
    }
};
BOTW_CHECK_SIZE(LastBossBeamAttackRoot, 0xd8);

} // namespace uking::ai
