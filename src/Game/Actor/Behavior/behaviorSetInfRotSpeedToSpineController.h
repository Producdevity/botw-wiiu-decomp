// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetInfRotSpeedToSpineController : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<void> mSavedSpeed;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetInfRotSpeedToSpineController, mSavedSpeed, 0x14);
    }
};
BOTW_CHECK_SIZE(SetInfRotSpeedToSpineController, 0x18);

} // namespace uking::behavior
