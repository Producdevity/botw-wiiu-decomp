// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OnTrgGuardOffTargetXLinkCreate : public ksys::act::ai::Behavior {
  public:
    static void destroy(OnTrgGuardOffTargetXLinkCreate* self, u32 flags);
};
BOTW_CHECK_SIZE(OnTrgGuardOffTargetXLinkCreate, 0x14);

} // namespace uking::behavior
