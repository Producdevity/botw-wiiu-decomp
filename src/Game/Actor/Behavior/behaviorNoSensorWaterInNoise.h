// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NoSensorWaterInNoise : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();

  protected:
    BOTW_PAD(0x14, 0x0c);
    u8 mFlag;
    BOTW_PAD(0x21, 3);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NoSensorWaterInNoise, mFlag, 0x20); }
};
BOTW_CHECK_SIZE(NoSensorWaterInNoise, 0x24);

} // namespace uking::behavior
