// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"

namespace ksys::eco {

class LevelSensor {
  public:
    void init(void* heap);
    void calculatePoints();

    BOTW_PAD(0x00, 0x04);
    be<f32> mPoints;
    be<f32> mEnemyPoints;
    be<f32> mWeaponPoints;
    BOTW_PAD(0x10, 0x04);
    be<f32> mOverridePoints;
    gptr<void> mRootIter;
    u8 mResHandle[0x40];
};
BOTW_CHECK_OFFSET(LevelSensor, mPoints, 0x04);
BOTW_CHECK_OFFSET(LevelSensor, mEnemyPoints, 0x08);
BOTW_CHECK_OFFSET(LevelSensor, mWeaponPoints, 0x0c);
BOTW_CHECK_OFFSET(LevelSensor, mOverridePoints, 0x14);
BOTW_CHECK_OFFSET(LevelSensor, mRootIter, 0x18);
BOTW_CHECK_OFFSET(LevelSensor, mResHandle, 0x1c);

} // namespace ksys::eco
