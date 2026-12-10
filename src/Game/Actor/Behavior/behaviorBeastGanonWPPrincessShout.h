// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class BeastGanonWPPrincessShout : public ksys::act::ai::Behavior {
  public:
    static void destroy(BeastGanonWPPrincessShout* self, u32 flags);
};
BOTW_CHECK_SIZE(BeastGanonWPPrincessShout, 0x14);

} // namespace uking::behavior
