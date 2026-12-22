// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ShortRangeBattleAlignment : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();
    void leave();

  protected:
    gptr<const be<u32>> mMode_s{};
    gptr<const be<f32>> mRange_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShortRangeBattleAlignment, mMode_s, 0x14);
        BOTW_CHECK_OFFSET(ShortRangeBattleAlignment, mRange_s, 0x18);
    }
};
BOTW_CHECK_SIZE(ShortRangeBattleAlignment, 0x1c);

} // namespace uking::behavior
