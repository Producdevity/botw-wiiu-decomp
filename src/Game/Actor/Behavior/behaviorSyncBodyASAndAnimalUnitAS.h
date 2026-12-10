// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SyncBodyASAndAnimalUnitAS : public ksys::act::ai::Behavior {
  public:
    void loadParams();

  protected:
    be<u32> mSyncData;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SyncBodyASAndAnimalUnitAS, mSyncData, 0x14); }
};
BOTW_CHECK_SIZE(SyncBodyASAndAnimalUnitAS, 0x18);

} // namespace uking::behavior
