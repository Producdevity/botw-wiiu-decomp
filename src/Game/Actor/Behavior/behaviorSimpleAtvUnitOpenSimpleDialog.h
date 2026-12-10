// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SimpleAtvUnitOpenSimpleDialog : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    BOTW_PAD(0x14, 0x31);
    u8 mIsOpened;
    BOTW_PAD(0x46, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mIsOpened, 0x45);
    }
};
BOTW_CHECK_SIZE(SimpleAtvUnitOpenSimpleDialog, 0x48);

} // namespace uking::behavior
