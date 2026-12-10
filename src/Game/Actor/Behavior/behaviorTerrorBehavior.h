// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class TerrorBehavior : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);
    void leave();
    bool updateForPreDelete();

  protected:
    BOTW_PAD(0x14, 0x3c);
    gptr<void> mTerrorEmitter;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(TerrorBehavior, mTerrorEmitter, 0x50); }
};
BOTW_CHECK_SIZE(TerrorBehavior, 0x54);

} // namespace uking::behavior
