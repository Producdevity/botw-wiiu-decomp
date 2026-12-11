// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerHoldNoise : public ksys::act::ai::Behavior {
  public:
    void calc();
    void leave();

  protected:
    gptr<const be<f32>> mNoiseScale;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerHoldNoise, mNoiseScale, 0x14); }
};
BOTW_CHECK_SIZE(PlayerHoldNoise, 0x18);

} // namespace uking::behavior
