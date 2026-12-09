// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossActorNormalMode : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mApproachWarpRate_s{};
    gptr<const be<f32>> mApproachStartDistance_s{};
    gptr<const be<f32>> mLeaveStartDistance_s{};
    gptr<const be<f32>> mLeaveStartTime_s{};
    gptr<const be<f32>> mWaitMinTime_s{};
    gptr<const be<f32>> mWaitMaxTime_s{};
    gptr<const be<f32>> mSecondHalfLifePercent_s{};
    gptr<const be<f32>> mFramesRestrictEarthRelease_s{};
    gptr<const be<f32>> mWarpPosDistFromPlayer_s{};
    gptr<const be<f32>> mStageMarginRateForEarthRelease_s{};
    gptr<const be<bool>> mIsManagedBtlMgr_s{};
    gptr<be<bool>> mFromSyncMode_d{};
    gptr<be<s32>> mEquipWeaponBufIndex_a{};
    gptr<be<bool>> mReturnFromBananaMode_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mApproachWarpRate_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mApproachStartDistance_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mLeaveStartDistance_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mLeaveStartTime_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mWaitMinTime_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mWaitMaxTime_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mSecondHalfLifePercent_s, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mFramesRestrictEarthRelease_s, 0x40);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mWarpPosDistFromPlayer_s, 0x44);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mStageMarginRateForEarthRelease_s, 0x48);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mIsManagedBtlMgr_s, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mFromSyncMode_d, 0x50);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mEquipWeaponBufIndex_a, 0x54);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mReturnFromBananaMode_a, 0x58);
    }
};
BOTW_CHECK_SIZE(PriestBossActorNormalMode, 0x5c);

} // namespace uking::ai
