// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ChangeCharacterStandingOnFlag : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<f32>> mHeightThreshold;
    gptr<const u8> mDisableStandingOn;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChangeCharacterStandingOnFlag, mHeightThreshold, 0x14);
        BOTW_CHECK_OFFSET(ChangeCharacterStandingOnFlag, mDisableStandingOn, 0x18);
    }
};
BOTW_CHECK_SIZE(ChangeCharacterStandingOnFlag, 0x1c);

} // namespace uking::behavior
