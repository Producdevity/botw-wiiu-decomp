// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class LynelBodyFitToGroundNormal : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<f32>> mFitRate;
    gptr<gptr<void>> mUnitHolder;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelBodyFitToGroundNormal, mFitRate, 0x14);
        BOTW_CHECK_OFFSET(LynelBodyFitToGroundNormal, mUnitHolder, 0x18);
    }
};
BOTW_CHECK_SIZE(LynelBodyFitToGroundNormal, 0x1c);

} // namespace uking::behavior
