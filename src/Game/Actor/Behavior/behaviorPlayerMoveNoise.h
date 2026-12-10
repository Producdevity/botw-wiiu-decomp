// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerMoveNoise : public ksys::act::ai::Behavior {
  public:
    void leave();
};
BOTW_CHECK_SIZE(PlayerMoveNoise, 0x14);

} // namespace uking::behavior
