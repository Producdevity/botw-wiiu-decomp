// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HorseNoise : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<f32>> mNoiseWait_s;
    gptr<const be<f32>> mNoiseCourbette_s;
    gptr<const be<f32>> mNoiseDamage_s;
    gptr<const be<f32>> mNoiseMoveShift_s;
    gptr<const be<f32>> mNoiseMoveBack_s;
    gptr<const be<f32>> mNoiseGear1_s;
    gptr<const be<f32>> mNoiseGear2_s;
    gptr<const be<f32>> mNoiseGear3_s;
    gptr<const be<f32>> mNoiseGearTop_s;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseNoise, mNoiseWait_s, 0x14);
        BOTW_CHECK_OFFSET(HorseNoise, mNoiseCourbette_s, 0x18);
        BOTW_CHECK_OFFSET(HorseNoise, mNoiseDamage_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseNoise, mNoiseMoveShift_s, 0x20);
        BOTW_CHECK_OFFSET(HorseNoise, mNoiseMoveBack_s, 0x24);
        BOTW_CHECK_OFFSET(HorseNoise, mNoiseGear1_s, 0x28);
        BOTW_CHECK_OFFSET(HorseNoise, mNoiseGear2_s, 0x2c);
        BOTW_CHECK_OFFSET(HorseNoise, mNoiseGear3_s, 0x30);
        BOTW_CHECK_OFFSET(HorseNoise, mNoiseGearTop_s, 0x34);
    }
};
BOTW_CHECK_SIZE(HorseNoise, 0x38);

} // namespace uking::behavior
