// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerTriggerNoise : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();

  protected:
    gptr<const be<f32>> mNoiseScale;
    u8 mSkipTrigger;
    BOTW_PAD(0x19, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerTriggerNoise, mNoiseScale, 0x14);
        BOTW_CHECK_OFFSET(PlayerTriggerNoise, mSkipTrigger, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerTriggerNoise, 0x1c);

} // namespace uking::behavior
