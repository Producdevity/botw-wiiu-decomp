// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class BeastGanonBgmCtrl : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);
    void enter();
    void calc();
    bool updateForPreDelete();

  protected:
    BOTW_PAD(0x14, 4);
    u8 mBgmStarted;
    BOTW_PAD(0x19, 3);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(BeastGanonBgmCtrl, mBgmStarted, 0x18); }
};
BOTW_CHECK_SIZE(BeastGanonBgmCtrl, 0x1c);

} // namespace uking::behavior
