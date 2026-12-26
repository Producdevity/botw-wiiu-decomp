// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HorseSetCollarBehavior : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    gptr<const be<s32>> mHorseShoeFrame_s;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseSetCollarBehavior, mHorseShoeFrame_s, 0x14);
    }
};
BOTW_CHECK_SIZE(HorseSetCollarBehavior, 0x18);

} // namespace uking::behavior
