// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkEmitShockWave : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mPower_s{};
    gptr<const be<s32>> mAttackIntensity_s{};
    gptr<const be<s32>> mEmitIntervalTime_s{};
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<f32>> mMaxScale_s{};
    gptr<const be<f32>> mScaleTime_s{};
    gptr<const be<bool>> mIsGuardPierce_s{};
    gptr<const be<bool>> mIsForceGuardBreak_s{};
    gptr<const be<bool>> mIsIniviciblePierce_s{};
    gptr<const be<bool>> mIsHeavy_s{};
    sead::SafeString mShockWaveActorName_s{};
    sead::SafeString mShockWavePartsKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mPower_s, 0x10);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mAttackIntensity_s, 0x14);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mEmitIntervalTime_s, 0x18);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mAtMinDamage_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mMaxScale_s, 0x20);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mScaleTime_s, 0x24);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mIsGuardPierce_s, 0x28);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mIsForceGuardBreak_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mIsIniviciblePierce_s, 0x30);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mIsHeavy_s, 0x34);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mShockWaveActorName_s, 0x38);
        BOTW_CHECK_OFFSET(ForkEmitShockWave, mShockWavePartsKey_s, 0x40);
    }
};
BOTW_CHECK_SIZE(ForkEmitShockWave, 0x48);

} // namespace uking::action
