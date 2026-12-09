// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRideShootingEnemyBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x50]{};
    gptr<const be<s32>> mTrackTime_s{};
    gptr<const be<s32>> mTrackTimeRand_s{};
    gptr<const be<s32>> mSlowTime_s{};
    gptr<const be<s32>> mSlowTimeRand_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mTrackTime_s, 0x70);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mTrackTimeRand_s, 0x74);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mSlowTime_s, 0x78);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mSlowTimeRand_s, 0x7c);
    }
};
BOTW_CHECK_SIZE(HorseRideShootingEnemyBattle, 0x80);

} // namespace uking::ai
