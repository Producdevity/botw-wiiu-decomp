// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerCutFall : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mParashawlInvalidTime_s{};
    gptr<const be<f32>> mFallSpAttackHeight_s{};
    gptr<const be<f32>> mFallSpAttackRadiusMin_s{};
    gptr<const be<f32>> mFallSpAttackRadiusMax_s{};
    gptr<const be<f32>> mFallSpAttackRadiusAdd_s{};
    gptr<const be<f32>> mFallSpAttackRadiusAddLSword_s{};
    gptr<const be<f32>> mFallSpLargeAttackRadius_s{};
    gptr<const be<s32>> mRumbleType_s{};
    gptr<const be<f32>> mRumblePowerMin_s{};
    gptr<const be<f32>> mRumblePowerMax_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerCutFall, mParashawlInvalidTime_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerCutFall, mFallSpAttackHeight_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerCutFall, mFallSpAttackRadiusMin_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerCutFall, mFallSpAttackRadiusMax_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerCutFall, mFallSpAttackRadiusAdd_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerCutFall, mFallSpAttackRadiusAddLSword_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerCutFall, mFallSpLargeAttackRadius_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerCutFall, mRumbleType_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerCutFall, mRumblePowerMin_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerCutFall, mRumblePowerMax_s, 0x38);
    }
};
BOTW_CHECK_SIZE(PlayerCutFall, 0x3c);

} // namespace uking::action
