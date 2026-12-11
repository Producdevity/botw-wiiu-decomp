// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerLandNoise : public ksys::act::ai::Behavior {
  public:
    static void destroy(PlayerLandNoise* self, u32 flags);
    void calc();
};
BOTW_CHECK_SIZE(PlayerLandNoise, 0x14);

} // namespace uking::behavior
