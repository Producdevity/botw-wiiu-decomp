// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NeckRotateToPlayer : public ksys::act::ai::Behavior {
  public:
    static void destroy(NeckRotateToPlayer* self, u32 flags);
};
BOTW_CHECK_SIZE(NeckRotateToPlayer, 0x14);

} // namespace uking::behavior
