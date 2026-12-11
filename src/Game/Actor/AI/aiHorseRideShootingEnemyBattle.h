// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRideShootingEnemyBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();

  protected:
    u8 mStatePad[0x50]{};
    gptr<const be<s32>> mTrackTime_s{};
    gptr<const be<s32>> mTrackTimeRand_s{};
    gptr<const be<s32>> mSlowTime_s{};
    gptr<const be<s32>> mSlowTimeRand_s{};
    be<f32> mField80{};
    be<f32> mField84{};
    be<f32> mField88{};
    be<u32> mField8c{};
    be<u32> mField90{};
    be<u32> mTrackTimeRandVal{};
    be<u32> mSlowTimeRandVal{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mTrackTime_s, 0x70);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mTrackTimeRand_s, 0x74);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mSlowTime_s, 0x78);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mSlowTimeRand_s, 0x7c);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mField80, 0x80);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mField84, 0x84);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mField88, 0x88);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mField8c, 0x8c);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mField90, 0x90);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mTrackTimeRandVal, 0x94);
        BOTW_CHECK_OFFSET(HorseRideShootingEnemyBattle, mSlowTimeRandVal, 0x98);
    }
};
BOTW_CHECK_SIZE(HorseRideShootingEnemyBattle, 0x9c);

} // namespace uking::ai
