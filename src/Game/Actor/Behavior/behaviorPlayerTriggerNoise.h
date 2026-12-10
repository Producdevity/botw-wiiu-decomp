// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerTriggerNoise : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    BOTW_PAD(0x14, 0x04);
    u8 mSkipTrigger;
    BOTW_PAD(0x19, 3);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerTriggerNoise, mSkipTrigger, 0x18); }
};
BOTW_CHECK_SIZE(PlayerTriggerNoise, 0x1c);

} // namespace uking::behavior
