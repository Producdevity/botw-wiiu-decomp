// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerMoveNoise : public ksys::act::ai::Behavior {
  public:
    void calc();
    void leave();

  protected:
    gptr<const be<f32>> mNoiseScale;
    gptr<const be<f32>> mSpeedMax;
    gptr<const be<f32>> mNoiseMax;
    gptr<const u8> mIsUse3DVel;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerMoveNoise, mNoiseScale, 0x14);
        BOTW_CHECK_OFFSET(PlayerMoveNoise, mSpeedMax, 0x18);
        BOTW_CHECK_OFFSET(PlayerMoveNoise, mNoiseMax, 0x1c);
        BOTW_CHECK_OFFSET(PlayerMoveNoise, mIsUse3DVel, 0x20);
    }
};
BOTW_CHECK_SIZE(PlayerMoveNoise, 0x24);

} // namespace uking::behavior
