// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SandwormTeraUpdateTypeSetter : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<u32>> mUpdateType;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormTeraUpdateTypeSetter, mUpdateType, 0x14);
    }
};
BOTW_CHECK_SIZE(SandwormTeraUpdateTypeSetter, 0x18);

} // namespace uking::behavior
