// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ActorFlagSetterAttensionNotice : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    gptr<const be<s32>> mMode_s;
    gptr<const be<bool>> mSetValue_s;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ActorFlagSetterAttensionNotice, mMode_s, 0x14);
        BOTW_CHECK_OFFSET(ActorFlagSetterAttensionNotice, mSetValue_s, 0x18);
    }
};
BOTW_CHECK_SIZE(ActorFlagSetterAttensionNotice, 0x1c);

} // namespace uking::behavior
