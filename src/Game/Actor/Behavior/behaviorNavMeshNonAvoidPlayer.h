// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NavMeshNonAvoidPlayer : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    be<u32> mNavMeshHandle;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NavMeshNonAvoidPlayer, mNavMeshHandle, 0x14); }
};
BOTW_CHECK_SIZE(NavMeshNonAvoidPlayer, 0x18);

} // namespace uking::behavior
