// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"

namespace ksys::eco {

class LevelSensor {
  public:
    void init(void* heap);

    BOTW_PAD(0x00, 0x18);
    gptr<void> mRootIter;
    u8 mResHandle[0x40];
};
BOTW_CHECK_OFFSET(LevelSensor, mRootIter, 0x18);
BOTW_CHECK_OFFSET(LevelSensor, mResHandle, 0x1c);

} // namespace ksys::eco
