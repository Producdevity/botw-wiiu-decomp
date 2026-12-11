// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class FootstepChanger : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<s32>> mDurationParam;
    sead::SafeString mFootstepName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FootstepChanger, mDurationParam, 0x14);
        BOTW_CHECK_OFFSET(FootstepChanger, mFootstepName, 0x18);
    }
};
BOTW_CHECK_SIZE(FootstepChanger, 0x20);

} // namespace uking::behavior
