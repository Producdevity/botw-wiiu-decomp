// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"

namespace uking::behavior {

class HorseTerrorBehavior : public TerrorBehavior {
  public:
    static void destroy(HorseTerrorBehavior* self, u32 flags);
    bool updateForPreDelete();
};
BOTW_CHECK_SIZE(HorseTerrorBehavior, 0xd8);

} // namespace uking::behavior
