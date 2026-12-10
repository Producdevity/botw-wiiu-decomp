// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SpeedTerror : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);
    void leave();

  protected:
    be<u32> mTerrorHandle;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SpeedTerror, mTerrorHandle, 0x14); }
};

} // namespace uking::behavior
