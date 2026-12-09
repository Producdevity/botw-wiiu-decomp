// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LandHumEnemyFindPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x9c]{};
    gptr<const be<s32>> mThrowWeaponPer_s{};
    gptr<const be<s32>> mNoChemSearchWpIdx_s{};
    gptr<const be<f32>> mExplosivesAvoidDist_s{};
    gptr<const be<f32>> mExplosivesAvoidSpeed_s{};
    gptr<const be<f32>> mExplosivesAvoidAng_s{};
    gptr<const be<f32>> mChemicalSearchDist_s{};
    gptr<const be<f32>> mNoSearchDist_s{};
    gptr<const be<f32>> mVoltage_s{};
    gptr<const be<f32>> mChemicalActionDist_s{};
    gptr<const be<f32>> mThrowWeaponDist_s{};
    gptr<const be<f32>> mNoBurnWaterDepth_s{};
    gptr<const be<f32>> mNearScaffoldDist_s{};
    gptr<const be<f32>> mClimbVmin_s{};
    gptr<const be<f32>> mClimbVmax_s{};
    gptr<const be<f32>> mClimbHmax_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mThrowWeaponPer_s, 0xbc);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mNoChemSearchWpIdx_s, 0xc0);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mExplosivesAvoidDist_s, 0xc4);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mExplosivesAvoidSpeed_s, 0xc8);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mExplosivesAvoidAng_s, 0xcc);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mChemicalSearchDist_s, 0xd0);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mNoSearchDist_s, 0xd4);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mVoltage_s, 0xd8);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mChemicalActionDist_s, 0xdc);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mThrowWeaponDist_s, 0xe0);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mNoBurnWaterDepth_s, 0xe4);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mNearScaffoldDist_s, 0xe8);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mClimbVmin_s, 0xec);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mClimbVmax_s, 0xf0);
        BOTW_CHECK_OFFSET(LandHumEnemyFindPlayer, mClimbHmax_s, 0xf4);
    }
};
BOTW_CHECK_SIZE(LandHumEnemyFindPlayer, 0xf8);

} // namespace uking::ai
