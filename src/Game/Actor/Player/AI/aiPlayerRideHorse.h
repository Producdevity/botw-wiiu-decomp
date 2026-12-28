// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PlayerRideHorse : public ksys::act::ai::Ai {
  public:
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mLynelRodeoCutNum_s{};
    gptr<const be<f32>> mDoForbidTime_s{};
    gptr<const be<f32>> mThrowPowerY_s{};
    gptr<const be<f32>> mThrowPowerF_s{};
    gptr<const be<f32>> mBackDismountSpeed_s{};
    gptr<const be<f32>> mWaistAngleApplyRateFoward_s{};
    gptr<const be<f32>> mWaistAngleApplyRateBack_s{};
    gptr<const be<f32>> mMoveNoise_s{};
    gptr<const be<f32>> mSwordAttackNoise_s{};
    gptr<const be<f32>> mAimAngleAddApplyAngle_s{};
    gptr<const be<f32>> mAimAngleAdd_s{};
    gptr<const be<f32>> mAimAngleAddApplySpeed_s{};
    gptr<const be<f32>> mLowerAngleWaitTime_s{};
    gptr<be<bool>> mHasToPlayRidingOnAS_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerRideHorse, mLynelRodeoCutNum_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mDoForbidTime_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mThrowPowerY_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mThrowPowerF_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mBackDismountSpeed_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mWaistAngleApplyRateFoward_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mWaistAngleApplyRateBack_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mMoveNoise_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mSwordAttackNoise_s, 0x40);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAimAngleAddApplyAngle_s, 0x44);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAimAngleAdd_s, 0x48);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAimAngleAddApplySpeed_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mLowerAngleWaitTime_s, 0x50);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mHasToPlayRidingOnAS_d, 0x54);
    }
};
BOTW_CHECK_SIZE(PlayerRideHorse, 0x58);

} // namespace uking::ai
