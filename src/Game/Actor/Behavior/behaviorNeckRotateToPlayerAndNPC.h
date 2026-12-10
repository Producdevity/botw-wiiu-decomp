// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NeckRotateToPlayerAndNPC : public ksys::act::ai::Behavior {
  public:
    static void destroy(NeckRotateToPlayerAndNPC* self, u32 flags);
    void leave();

  protected:
    BOTW_PAD(0x14, 0x10);
    be<u32> mTargetHandle;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NeckRotateToPlayerAndNPC, mTargetHandle, 0x24);
    }
};
BOTW_CHECK_SIZE(NeckRotateToPlayerAndNPC, 0x28);

} // namespace uking::behavior
