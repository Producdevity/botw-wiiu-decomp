// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WizzrobeCombat : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeatherMagicRate_s{};
    gptr<const be<s32>> mSummonRate_s{};
    gptr<const be<s32>> mSummonBufferSize_s{};
    gptr<const be<s32>> mMaxHeightLevel_s{};
    gptr<const be<s32>> mSummonCount_s{};
    gptr<const be<f32>> mAttackLength_s{};
    gptr<const be<f32>> mHeightOffset_s{};
    sead::SafeString mSummonBufferKey_s{};
    gptr<const sead::Vector3f> mTargetOffset_s{};
    gptr<be<s32>> mSummonCount_a{};
    gptr<be<bool>> mIsWizzrobeInBattleAreaFlag_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeCombat, mWeatherMagicRate_s, 0x20);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mSummonRate_s, 0x24);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mSummonBufferSize_s, 0x28);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mMaxHeightLevel_s, 0x2c);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mSummonCount_s, 0x30);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mAttackLength_s, 0x34);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mHeightOffset_s, 0x38);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mSummonBufferKey_s, 0x3c);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mTargetOffset_s, 0x44);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mSummonCount_a, 0x48);
        BOTW_CHECK_OFFSET(WizzrobeCombat, mIsWizzrobeInBattleAreaFlag_a, 0x4c);
    }
};
BOTW_CHECK_SIZE(WizzrobeCombat, 0x50);

} // namespace uking::ai
