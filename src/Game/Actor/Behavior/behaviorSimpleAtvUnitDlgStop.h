// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SimpleAtvUnitDlgStop : public ksys::act::ai::Behavior {
  public:
    static void destroy(SimpleAtvUnitDlgStop* self, u32 flags);

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<gptr<void>> mAtvUnitHolder;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SimpleAtvUnitDlgStop, mAtvUnitHolder, 0x18); }
};
BOTW_CHECK_SIZE(SimpleAtvUnitDlgStop, 0x1c);

} // namespace uking::behavior
