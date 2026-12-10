// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GiantGuardWeakPoint : public ksys::act::ai::Behavior {
  public:
    void leave();

  protected:
    BOTW_PAD(0x14, 0x40);
    be<u32> mGuardState;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mGuardState, 0x54); }
};

} // namespace uking::behavior
