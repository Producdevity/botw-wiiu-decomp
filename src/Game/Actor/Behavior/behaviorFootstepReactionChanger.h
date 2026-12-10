// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class FootstepReactionChanger : public ksys::act::ai::Behavior {
  public:
    void leave();
};
BOTW_CHECK_SIZE(FootstepReactionChanger, 0x14);

} // namespace uking::behavior
