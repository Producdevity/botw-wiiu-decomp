// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LandHumGourmandEnemyNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();

  protected:
    u8 mStatePad[0x2a0]{};
    gptr<const be<s32>> mRefindBaitTime_s{};
    gptr<const be<s32>> mEatArea_s{};
    gptr<const be<s32>> mEatNavType_s{};
    u8 mPad_1[0x18]{};
    gptr<void> mTargetBaitActorLink_a{};
    gptr<be<bool>> mIsTrgChangeUnderWaterState_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandHumGourmandEnemyNormal, mRefindBaitTime_s, 0x2c0);
        BOTW_CHECK_OFFSET(LandHumGourmandEnemyNormal, mEatArea_s, 0x2c4);
        BOTW_CHECK_OFFSET(LandHumGourmandEnemyNormal, mEatNavType_s, 0x2c8);
        BOTW_CHECK_OFFSET(LandHumGourmandEnemyNormal, mTargetBaitActorLink_a, 0x2e4);
        BOTW_CHECK_OFFSET(LandHumGourmandEnemyNormal, mIsTrgChangeUnderWaterState_a, 0x2e8);
    }
};
BOTW_CHECK_SIZE(LandHumGourmandEnemyNormal, 0x2ec);

} // namespace uking::ai
