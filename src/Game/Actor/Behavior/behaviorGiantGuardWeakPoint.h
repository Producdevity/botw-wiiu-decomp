// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GiantGuardWeakPoint : public ksys::act::ai::Behavior {
  public:
    static void destroy(GiantGuardWeakPoint* self, u32 flags);
    void leave();

  protected:
    BOTW_PAD(0x14, 0x40);
    be<u32> mGuardState;
    BOTW_PAD(0x58, 0x58);
    gptr<gptr<void>> mUnitHolder;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mGuardState, 0x54);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mUnitHolder, 0xb0);
    }
};
BOTW_CHECK_SIZE(GiantGuardWeakPoint, 0xb4);

} // namespace uking::behavior
