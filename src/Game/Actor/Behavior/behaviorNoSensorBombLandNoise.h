// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NoSensorBombLandNoise : public ksys::act::ai::Behavior {
  public:
    static NoSensorBombLandNoise* construct(NoSensorBombLandNoise* self, const InitArg* arg);
    void enter();
    void calc();

  protected:
    BOTW_PAD(0x14, 0x0c);
    gptr<const be<s32>> mDelayFramesParam;
    be<u32> mState24;
    be<u32> mState28;
    be<f32> mDelayTimer;
    be<f32> mTimer30;
    u8 mFlag34;
    u8 mHasEmitted;
    BOTW_PAD(0x36, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mDelayFramesParam, 0x20);
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mState24, 0x24);
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mState28, 0x28);
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mDelayTimer, 0x2c);
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mTimer30, 0x30);
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mFlag34, 0x34);
        BOTW_CHECK_OFFSET(NoSensorBombLandNoise, mHasEmitted, 0x35);
    }
};
BOTW_CHECK_SIZE(NoSensorBombLandNoise, 0x38);

} // namespace uking::behavior
