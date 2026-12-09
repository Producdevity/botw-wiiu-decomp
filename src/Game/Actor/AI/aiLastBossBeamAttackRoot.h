// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LastBossBeamAttackRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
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
    }
};
BOTW_CHECK_SIZE(LastBossBeamAttackRoot, 0x64);

} // namespace uking::ai
