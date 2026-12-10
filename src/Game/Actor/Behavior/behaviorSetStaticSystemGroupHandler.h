// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetStaticSystemGroupHandler : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const u8> mResetOnLeave;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetStaticSystemGroupHandler, mResetOnLeave, 0x18);
    }
};
BOTW_CHECK_SIZE(SetStaticSystemGroupHandler, 0x1c);

} // namespace uking::behavior
