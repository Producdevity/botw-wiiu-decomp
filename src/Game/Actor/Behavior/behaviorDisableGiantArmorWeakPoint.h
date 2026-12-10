// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class DisableGiantArmorWeakPoint : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<s32>> mPartIdxParam;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DisableGiantArmorWeakPoint, mPartIdxParam, 0x14);
    }
};
BOTW_CHECK_SIZE(DisableGiantArmorWeakPoint, 0x18);

} // namespace uking::behavior
