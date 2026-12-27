// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerRideHorse : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mAccelerateInputDelayGear0_s{};
    gptr<const be<s32>> mAccelerateInputDelayGear1_s{};
    gptr<const be<s32>> mAccelerateInputDelayGear2_s{};
    gptr<const be<s32>> mAccelerateInputDelayGear3_s{};
    gptr<const be<s32>> mAccelerateInputDelayGearTop_s{};
    gptr<const be<s32>> mAccInputIgnoreFramesGear0_s{};
    gptr<const be<s32>> mAccInputIgnoreFramesGear1_s{};
    gptr<const be<s32>> mAccInputIgnoreFramesGear2_s{};
    gptr<const be<s32>> mAccInputIgnoreFramesGear3_s{};
    gptr<const be<s32>> mAccInputIgnoreFramesGearTop_s{};
    gptr<const be<f32>> mDecelerateInputThreshold_s{};
    gptr<const be<f32>> mStopInputFrames_s{};
    gptr<const be<f32>> mAccelerateInputThreshold_s{};
    gptr<const be<f32>> mMoveBackInputThreshold_s{};
    gptr<const be<f32>> mStickXClampAtGear0_s{};
    gptr<const be<f32>> mTurnStickXInputThreshold_s{};
    gptr<const be<f32>> mConstraintBreakThreshold_s{};
    gptr<be<bool>> mHasToPlayRidingOnAS_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccelerateInputDelayGear0_s, 0x10);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccelerateInputDelayGear1_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccelerateInputDelayGear2_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccelerateInputDelayGear3_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccelerateInputDelayGearTop_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccInputIgnoreFramesGear0_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccInputIgnoreFramesGear1_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccInputIgnoreFramesGear2_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccInputIgnoreFramesGear3_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccInputIgnoreFramesGearTop_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mDecelerateInputThreshold_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mStopInputFrames_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mAccelerateInputThreshold_s, 0x40);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mMoveBackInputThreshold_s, 0x44);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mStickXClampAtGear0_s, 0x48);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mTurnStickXInputThreshold_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mConstraintBreakThreshold_s, 0x50);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mHasToPlayRidingOnAS_d, 0x54);
    }
};
BOTW_CHECK_SIZE(PlayerRideHorse, 0x58);

} // namespace uking::action
