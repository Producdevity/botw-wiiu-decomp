// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OffSmallRagdollReaction : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    u8 mSavedFlag;
    BOTW_PAD(0x15, 3);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OffSmallRagdollReaction, mSavedFlag, 0x14); }
};
BOTW_CHECK_SIZE(OffSmallRagdollReaction, 0x18);

} // namespace uking::behavior
