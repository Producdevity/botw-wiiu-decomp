// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class LynelStandBody : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x08);
    gptr<gptr<void>> mUnitHolder;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(LynelStandBody, mUnitHolder, 0x1c); }
};
BOTW_CHECK_SIZE(LynelStandBody, 0x20);

} // namespace uking::behavior
