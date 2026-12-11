// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AnimalNeckRotate : public ksys::act::ai::Behavior {
  public:
    static void destroy(AnimalNeckRotate* self, u32 flags);
    void leave();

  protected:
    BOTW_PAD(0x14, 0x10);
    u8 mTimer[0x08];

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AnimalNeckRotate, mTimer, 0x24); }
};
BOTW_CHECK_SIZE(AnimalNeckRotate, 0x2c);

} // namespace uking::behavior
