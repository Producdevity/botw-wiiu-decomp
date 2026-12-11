// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SpeedEmitInterest : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<s32>> mPriority;
    gptr<const be<f32>> mSpeedThreshold;
    gptr<const u8> mInterestMask;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SpeedEmitInterest, mPriority, 0x14);
        BOTW_CHECK_OFFSET(SpeedEmitInterest, mSpeedThreshold, 0x18);
        BOTW_CHECK_OFFSET(SpeedEmitInterest, mInterestMask, 0x1c);
    }
};
BOTW_CHECK_SIZE(SpeedEmitInterest, 0x20);

} // namespace uking::behavior
