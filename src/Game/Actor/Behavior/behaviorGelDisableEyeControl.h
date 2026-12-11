// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GelDisableEyeControl : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const u8> mResetTimer;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GelDisableEyeControl, mResetTimer, 0x14); }
};
BOTW_CHECK_SIZE(GelDisableEyeControl, 0x18);

} // namespace uking::behavior
