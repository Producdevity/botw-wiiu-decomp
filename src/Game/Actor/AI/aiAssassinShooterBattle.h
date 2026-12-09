// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinShooterBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mTiredTime_s{};
    gptr<const be<f32>> mWarpDistNear_s{};
    gptr<const be<f32>> mWarpDistFar_s{};
    gptr<const be<f32>> mTerritoryDist_s{};
    gptr<const be<f32>> mTiredGrHeight_s{};
    gptr<const be<f32>> mIntervalIntensity_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinShooterBattle, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(AssassinShooterBattle, mTiredTime_s, 0x24);
        BOTW_CHECK_OFFSET(AssassinShooterBattle, mWarpDistNear_s, 0x28);
        BOTW_CHECK_OFFSET(AssassinShooterBattle, mWarpDistFar_s, 0x2c);
        BOTW_CHECK_OFFSET(AssassinShooterBattle, mTerritoryDist_s, 0x30);
        BOTW_CHECK_OFFSET(AssassinShooterBattle, mTiredGrHeight_s, 0x34);
        BOTW_CHECK_OFFSET(AssassinShooterBattle, mIntervalIntensity_s, 0x38);
    }
};
BOTW_CHECK_SIZE(AssassinShooterBattle, 0x3c);

} // namespace uking::ai
