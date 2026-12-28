// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerCutTurnLSword : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mEnergyMove_s{};
    gptr<const be<f32>> mEnergyLastAttack_s{};
    gptr<const be<f32>> mMaxSpeedF_s{};
    gptr<const be<f32>> mAccSpeed_s{};
    gptr<const be<f32>> mDecSpeed_s{};
    gptr<const be<f32>> mSpAttackRadiusMin_s{};
    gptr<const be<f32>> mSpAttackRadiusMax_s{};
    gptr<const be<f32>> mSpAttackRadiusAdd_s{};
    gptr<const be<f32>> mSpAttackCheckUnderDist_s{};
    gptr<const be<f32>> mSpLargeAttackRadius_s{};
    gptr<const be<s32>> mRumbleType_s{};
    gptr<const be<f32>> mRumblePowerMin_s{};
    gptr<const be<f32>> mRumblePowerMax_s{};
    gptr<const be<f32>> mEnergyChargeStart_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mEnergyMove_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mEnergyLastAttack_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mMaxSpeedF_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mAccSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mDecSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mSpAttackRadiusMin_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mSpAttackRadiusMax_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mSpAttackRadiusAdd_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mSpAttackCheckUnderDist_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mSpLargeAttackRadius_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mRumbleType_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mRumblePowerMin_s, 0x40);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mRumblePowerMax_s, 0x44);
        BOTW_CHECK_OFFSET(PlayerCutTurnLSword, mEnergyChargeStart_s, 0x48);
    }
};
BOTW_CHECK_SIZE(PlayerCutTurnLSword, 0x4c);

} // namespace uking::action
