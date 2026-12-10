// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class UnderSelectedReactionNoAction : public ksys::act::ai::Behavior {
  public:
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const be<s32>> mReactionID;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(UnderSelectedReactionNoAction, mReactionID, 0x18);
    }
};
BOTW_CHECK_SIZE(UnderSelectedReactionNoAction, 0x1c);

} // namespace uking::behavior
