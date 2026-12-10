// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetIgnoreReboundDCCallback : public ksys::act::ai::Behavior {
  public:
    void leave();

  protected:
    BOTW_PAD(0x14, 0x0c);
    be<u32> mCallbackNode;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetIgnoreReboundDCCallback, mCallbackNode, 0x20);
    }
};

} // namespace uking::behavior
