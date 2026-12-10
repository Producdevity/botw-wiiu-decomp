// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AnimalCounterFlagOn : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<u8> mCounterFlag;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AnimalCounterFlagOn, mCounterFlag, 0x14); }
};
BOTW_CHECK_SIZE(AnimalCounterFlagOn, 0x18);

} // namespace uking::behavior
