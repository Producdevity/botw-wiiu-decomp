// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkNormalRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mShiekSensorLeadDistance_s{};
    gptr<const be<f32>> mShiekSensorGoalTolerance_s{};
    gptr<const be<f32>> mShiekSensorTargetFowardOffset_s{};
    gptr<const be<f32>> mBattleAggressionRange_s{};
    gptr<const be<f32>> mHowlAtEnemyRange_s{};
    gptr<const be<f32>> mUtilityWantsToHunt_s{};
    gptr<const be<f32>> mWarpToPlayerDistance_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mShiekSensorLeadDistance_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mShiekSensorGoalTolerance_s, 0x24);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mShiekSensorTargetFowardOffset_s, 0x28);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mBattleAggressionRange_s, 0x2c);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mHowlAtEnemyRange_s, 0x30);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mUtilityWantsToHunt_s, 0x34);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mWarpToPlayerDistance_s, 0x38);
    }
};
BOTW_CHECK_SIZE(WolfLinkNormalRoot, 0x3c);

} // namespace uking::ai
