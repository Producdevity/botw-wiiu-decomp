// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SyncASFrameToAnimalUnit : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<s32>> mTargetSlot;
    gptr<const be<s32>> mSourceSlot;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SyncASFrameToAnimalUnit, mTargetSlot, 0x14);
        BOTW_CHECK_OFFSET(SyncASFrameToAnimalUnit, mSourceSlot, 0x18);
    }
};
BOTW_CHECK_SIZE(SyncASFrameToAnimalUnit, 0x1c);

} // namespace uking::behavior
