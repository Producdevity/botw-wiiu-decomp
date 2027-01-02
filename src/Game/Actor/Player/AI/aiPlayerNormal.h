// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PlayerNormal : public ksys::act::ai::Ai {
  public:
    static PlayerNormal* construct(PlayerNormal* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    u8 mStatePad[0x28]{};
    gptr<const be<f32>> mEquipNoiseValue_s{};
    gptr<const be<f32>> mAttackNoiseValue_s{};
    gptr<const be<f32>> mArrowReadyNoiseValue_s{};
    gptr<const be<f32>> mParashawlInvalidHeight_s{};
    gptr<const be<f32>> mParashawlInvalidHeightSurfing_s{};
    gptr<const be<f32>> mForceSlipSpeed_s{};
    gptr<const be<f32>> mDoForbidTime_s{};
    gptr<const be<f32>> mNoRideJumpDiffY_s{};
    gptr<const be<f32>> mDashUpEnableSpeed_s{};
    gptr<const be<f32>> mEnergyPerChargeLv_s{};
    gptr<const be<f32>> mEnergyChargeStart_s{};
    gptr<const be<f32>> mWallSlipEnableSpeed_s{};
    gptr<const be<f32>> mCutAddSpeedRate_s{};
    gptr<const be<f32>> mCutAddSpeedMax_s{};
    gptr<const be<f32>> mCutAddSpeedDec_s{};
    gptr<const be<f32>> mHorseCallTime_s{};
    gptr<const be<f32>> mSwordSearchAngle_s{};
    gptr<const be<f32>> mDoClimbForbidTime_s{};
    gptr<const be<f32>> mDoClimbForbidAngVel_s{};
    gptr<const be<f32>> mInWaterTimeForRagdoll_s{};
    gptr<const be<f32>> mToFallHeightForJustRush_s{};
    BOTW_PAD(0x9c, 0xbc);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerNormal, mEquipNoiseValue_s, 0x48);
        BOTW_CHECK_OFFSET(PlayerNormal, mAttackNoiseValue_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerNormal, mArrowReadyNoiseValue_s, 0x50);
        BOTW_CHECK_OFFSET(PlayerNormal, mParashawlInvalidHeight_s, 0x54);
        BOTW_CHECK_OFFSET(PlayerNormal, mParashawlInvalidHeightSurfing_s, 0x58);
        BOTW_CHECK_OFFSET(PlayerNormal, mForceSlipSpeed_s, 0x5c);
        BOTW_CHECK_OFFSET(PlayerNormal, mDoForbidTime_s, 0x60);
        BOTW_CHECK_OFFSET(PlayerNormal, mNoRideJumpDiffY_s, 0x64);
        BOTW_CHECK_OFFSET(PlayerNormal, mDashUpEnableSpeed_s, 0x68);
        BOTW_CHECK_OFFSET(PlayerNormal, mEnergyPerChargeLv_s, 0x6c);
        BOTW_CHECK_OFFSET(PlayerNormal, mEnergyChargeStart_s, 0x70);
        BOTW_CHECK_OFFSET(PlayerNormal, mWallSlipEnableSpeed_s, 0x74);
        BOTW_CHECK_OFFSET(PlayerNormal, mCutAddSpeedRate_s, 0x78);
        BOTW_CHECK_OFFSET(PlayerNormal, mCutAddSpeedMax_s, 0x7c);
        BOTW_CHECK_OFFSET(PlayerNormal, mCutAddSpeedDec_s, 0x80);
        BOTW_CHECK_OFFSET(PlayerNormal, mHorseCallTime_s, 0x84);
        BOTW_CHECK_OFFSET(PlayerNormal, mSwordSearchAngle_s, 0x88);
        BOTW_CHECK_OFFSET(PlayerNormal, mDoClimbForbidTime_s, 0x8c);
        BOTW_CHECK_OFFSET(PlayerNormal, mDoClimbForbidAngVel_s, 0x90);
        BOTW_CHECK_OFFSET(PlayerNormal, mInWaterTimeForRagdoll_s, 0x94);
        BOTW_CHECK_OFFSET(PlayerNormal, mToFallHeightForJustRush_s, 0x98);
    }
};
BOTW_CHECK_SIZE(PlayerNormal, 0x158);

} // namespace uking::ai
