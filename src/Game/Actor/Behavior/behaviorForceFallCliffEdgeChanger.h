// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ForceFallCliffEdgeChanger : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const u8> mEnableForceFall;
    u8 mPrevForceFall;
    BOTW_PAD(0x19, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForceFallCliffEdgeChanger, mEnableForceFall, 0x14);
        BOTW_CHECK_OFFSET(ForceFallCliffEdgeChanger, mPrevForceFall, 0x18);
    }
};
BOTW_CHECK_SIZE(ForceFallCliffEdgeChanger, 0x1c);

} // namespace uking::behavior
