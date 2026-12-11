// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class InWaterNoise : public ksys::act::ai::Behavior {
  public:
    static void destroy(InWaterNoise* self, u32 flags);
    void calc();
};
BOTW_CHECK_SIZE(InWaterNoise, 0x14);

} // namespace uking::behavior
