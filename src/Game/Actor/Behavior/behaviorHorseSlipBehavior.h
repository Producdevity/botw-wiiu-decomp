// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HorseSlipBehavior : public ksys::act::ai::Behavior {
  public:
    static HorseSlipBehavior* construct(HorseSlipBehavior* self, const InitArg* arg);
    void enter();
    void calc();
    void leave();

  protected:
    be<u32> mParams[14];
    be<f32> mTimerA;
    be<f32> mTimerB;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseSlipBehavior, mParams, 0x14);
        BOTW_CHECK_OFFSET(HorseSlipBehavior, mTimerA, 0x4c);
        BOTW_CHECK_OFFSET(HorseSlipBehavior, mTimerB, 0x50);
    }
};
BOTW_CHECK_SIZE(HorseSlipBehavior, 0x54);

} // namespace uking::behavior
