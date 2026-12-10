// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NoSensorBombLandNoise : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    BOTW_PAD(0x14, 0x0c);
    gptr<const be<s32>> mDelayFramesParam;
    BOTW_PAD(0x24, 0x08);
    be<f32> mDelayTimer;
    BOTW_PAD(0x30, 0x05);
    u8 mHasEmitted;
    BOTW_PAD(0x36, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mDelayFramesParam, 0x20);
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mDelayTimer, 0x2c);
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mHasEmitted, 0x35);
    }
};
BOTW_CHECK_SIZE(NoSensorBombLandNoise, 0x38);

} // namespace uking::behavior
