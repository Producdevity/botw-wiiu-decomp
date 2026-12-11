// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerSlipXLinkEventBehavior : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x10);
    be<u32> mTimer0;
    be<u32> mTimer1;
    u8 mFlag2c;
    u8 mIsActive;
    BOTW_PAD(0x2e, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSlipXLinkEventBehavior, mTimer0, 0x24);
        BOTW_CHECK_OFFSET(PlayerSlipXLinkEventBehavior, mTimer1, 0x28);
        BOTW_CHECK_OFFSET(PlayerSlipXLinkEventBehavior, mIsActive, 0x2d);
    }
};
BOTW_CHECK_SIZE(PlayerSlipXLinkEventBehavior, 0x30);

} // namespace uking::behavior
