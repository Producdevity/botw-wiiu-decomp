// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "prim/seadBitFlag.h"

namespace uking::ai {

class PlayerRideHorse : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    struct Timer {
        be<f32> value{};
        be<f32> previous{};
        be<f32> rate{};
    };

    // What the rider may do in the current frame.
    struct RideState {
        void* horse = nullptr;
        bool isCutting = false;
        bool canDismount = true;
        bool canAim = true;
        bool canSteer = true;
        bool isHorseInControl = false;
    };

    bool isAiming() const;
    bool matchesMode(u32 name_offset, u32 mode) const;

    void updateFacingAngle();
    void resetInterruptedCut();
    void updateWaistAngle(const void* horse_actor);
    void updateCutFlag(RideState& state);
    void updateHorseControl(RideState& state);
    void startMountAction();
    void updateNoise(const RideState& state);
    bool updateDismountRequest(const RideState& state);
    bool tryGetOff(const RideState& state);

    void updateLowerBody(const RideState& state);
    void aimLowerBody(f32 rate, f32 blend);
    void endLowerBodyAim(f32 rate, f32 blend, bool is_horse_in_control);
    void resetLowerBody();
    void playLowerBody(const char* name, f32 blend);
    void playLowerBodyAt(const char* name, f32 blend, f32 position);
    void playUpperBody(const char* name);
    void turnLowerBody(const char* name, f32 angle, f32 blend);
    void setBodyRate(f32 rate);

    void updateCut(const RideState& state);
    void startCharge();
    void startCut();
    void updateCutAttack(const RideState& state);
    void stopDamagePose();
    void updateRideFlags();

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
    u8 mIsLowerBodyAiming{};
    u8 mIsAimingBack{};
    u8 mIsChargeCut{};
    sead::BitFlag8 mHorseControlFlags{};
    // Runs while the lower body keeps its aiming pose.
    Timer mLowerAngleTimer{};
    be<f32> mFlickTime{};
    be<f32> mFlickCooldown{};
    sead::BitFlag8 mFlickFlags{};
    u8 mIsRidingNonAnimal{};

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
        BOTW_CHECK_OFFSET(PlayerRideHorse, mIsLowerBodyAiming, 0x58);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mIsAimingBack, 0x59);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mIsChargeCut, 0x5a);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mHorseControlFlags, 0x5b);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mLowerAngleTimer, 0x5c);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mFlickTime, 0x68);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mFlickCooldown, 0x6c);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mFlickFlags, 0x70);
        BOTW_CHECK_OFFSET(PlayerRideHorse, mIsRidingNonAnimal, 0x71);
    }
};
BOTW_CHECK_SIZE(PlayerRideHorse, 0x74);

} // namespace uking::ai
