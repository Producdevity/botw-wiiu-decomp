// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerCutHorseJump : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mAttackRate_s{};
    gptr<const be<f32>> mFallSpAttackHeight_s{};
    gptr<const be<f32>> mFallSpAttackRadiusMin_s{};
    gptr<const be<f32>> mFallSpAttackRadiusMax_s{};
    gptr<const be<f32>> mFallSpAttackRadiusAdd_s{};
    gptr<const be<f32>> mFallSpAttackRadiusAddLSword_s{};
    gptr<const be<f32>> mFallSpAttackCheckUnderDist_s{};
    gptr<const be<f32>> mFallSpLargeAttackRadius_s{};
    gptr<const be<s32>> mRumbleType_s{};
    gptr<const be<f32>> mRumblePowerMin_s{};
    gptr<const be<f32>> mRumblePowerMax_s{};
    gptr<const be<f32>> mParashawlInvalidTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mAttackRate_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mFallSpAttackHeight_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mFallSpAttackRadiusMin_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mFallSpAttackRadiusMax_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mFallSpAttackRadiusAdd_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mFallSpAttackRadiusAddLSword_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mFallSpAttackCheckUnderDist_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mFallSpLargeAttackRadius_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mRumbleType_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mRumblePowerMin_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mRumblePowerMax_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerCutHorseJump, mParashawlInvalidTime_s, 0x40);
    }
};
BOTW_CHECK_SIZE(PlayerCutHorseJump, 0x44);

} // namespace uking::action
