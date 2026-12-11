// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SimpleAtvUnitOpenSimpleDialog : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();

  protected:
    BOTW_PAD(0x14, 0x2c);
    be<f32> mWaitTimer;
    u8 mIsReady;
    u8 mIsOpened;
    BOTW_PAD(0x46, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mWaitTimer, 0x40);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mIsReady, 0x44);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mIsOpened, 0x45);
    }
};
BOTW_CHECK_SIZE(SimpleAtvUnitOpenSimpleDialog, 0x48);

} // namespace uking::behavior
