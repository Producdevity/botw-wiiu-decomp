// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetAttensionASEvent : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    BOTW_PAD(0x14, 0x08);
    u8 mIsTriggered;
    BOTW_PAD(0x1d, 3);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SetAttensionASEvent, mIsTriggered, 0x1c); }
};
BOTW_CHECK_SIZE(SetAttensionASEvent, 0x20);

} // namespace uking::behavior
