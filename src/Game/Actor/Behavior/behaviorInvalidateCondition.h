// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class InvalidateCondition : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const u8> mDisableBit0;
    gptr<const u8> mDisableBit1;
    gptr<const u8> mDisableBit2;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InvalidateCondition, mDisableBit0, 0x14);
        BOTW_CHECK_OFFSET(InvalidateCondition, mDisableBit1, 0x18);
        BOTW_CHECK_OFFSET(InvalidateCondition, mDisableBit2, 0x1c);
    }
};
BOTW_CHECK_SIZE(InvalidateCondition, 0x20);

} // namespace uking::behavior
