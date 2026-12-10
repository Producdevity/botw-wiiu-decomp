// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetBasicThrownEnemyDCCallback : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    be<u32> mCallbackA;
    BOTW_PAD(0x18, 0x10);
    be<u32> mCallbackB;
    BOTW_PAD(0x2c, 0x10);
    be<u32> mCallbackC;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetBasicThrownEnemyDCCallback, mCallbackA, 0x14);
        BOTW_CHECK_OFFSET(SetBasicThrownEnemyDCCallback, mCallbackB, 0x28);
        BOTW_CHECK_OFFSET(SetBasicThrownEnemyDCCallback, mCallbackC, 0x3c);
    }
};
BOTW_CHECK_SIZE(SetBasicThrownEnemyDCCallback, 0x40);

} // namespace uking::behavior
