// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TimelineAI : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    gptr<const be<s32>> mIntervalToCheckSchedule_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(TimelineAI, mIntervalToCheckSchedule_s, 0x20); }
};
BOTW_CHECK_SIZE(TimelineAI, 0x24);

} // namespace uking::ai
