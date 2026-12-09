// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossPhaseFinish : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<f32>> mStartDemoDelayFrames_s{};
    gptr<const be<s32>> mPriestBossStartPhase_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossPhaseFinish, mStartDemoDelayFrames_s, 0x50);
        BOTW_CHECK_OFFSET(PriestBossPhaseFinish, mPriestBossStartPhase_m, 0x54);
    }
};
BOTW_CHECK_SIZE(PriestBossPhaseFinish, 0x58);

} // namespace uking::ai
