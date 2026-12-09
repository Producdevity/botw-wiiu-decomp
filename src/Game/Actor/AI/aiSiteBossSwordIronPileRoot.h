// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSwordIronPileRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mFallWaitCount_s{};
    gptr<const be<f32>> mFallSpeed_s{};
    gptr<const be<f32>> mSlopeRate_s{};
    gptr<const be<s32>> mAddAtkPower_m{};
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackPowerForPlayer_m{};
    gptr<const be<s32>> mAtMinDamage_m{};
    sead::SafeString mActorName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mFallWaitCount_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mFallSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mSlopeRate_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mAddAtkPower_m, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mAttackPower_m, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mAttackPowerForPlayer_m, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mAtMinDamage_m, 0x38);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mActorName_m, 0x3c);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordIronPileRoot, 0x44);

} // namespace uking::ai
