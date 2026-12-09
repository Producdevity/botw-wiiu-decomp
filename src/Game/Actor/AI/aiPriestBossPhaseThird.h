// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossPhaseThird : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<s32>> mBreakIronBallCount_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossPhaseThird, mBreakIronBallCount_s, 0x50);
    }
};
BOTW_CHECK_SIZE(PriestBossPhaseThird, 0x54);

} // namespace uking::ai
