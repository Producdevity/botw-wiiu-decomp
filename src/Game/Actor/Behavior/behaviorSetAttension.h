// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetAttension : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<u32>> mMode;
    be<u32> mTargetName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetAttension, mMode, 0x14);
        BOTW_CHECK_OFFSET(SetAttension, mTargetName, 0x18);
    }
};
BOTW_CHECK_SIZE(SetAttension, 0x1c);

} // namespace uking::behavior
