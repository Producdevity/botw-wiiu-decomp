// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossPhaseFourth : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<s32>> mSimAtkMax_s{};
    gptr<const be<s32>> mBowEquipMax_s{};
    gptr<const be<f32>> mRespawnSpan_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossPhaseFourth, mSimAtkMax_s, 0x50);
        BOTW_CHECK_OFFSET(PriestBossPhaseFourth, mBowEquipMax_s, 0x54);
        BOTW_CHECK_OFFSET(PriestBossPhaseFourth, mRespawnSpan_s, 0x58);
    }
};
BOTW_CHECK_SIZE(PriestBossPhaseFourth, 0x5c);

} // namespace uking::ai
