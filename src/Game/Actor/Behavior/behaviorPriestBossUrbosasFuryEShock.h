// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PriestBossUrbosasFuryEShock : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    gptr<u8> mSrcFlag;
    gptr<u8> mDstFlag;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossUrbosasFuryEShock, mSrcFlag, 0x14);
        BOTW_CHECK_OFFSET(PriestBossUrbosasFuryEShock, mDstFlag, 0x18);
    }
};
BOTW_CHECK_SIZE(PriestBossUrbosasFuryEShock, 0x1c);

} // namespace uking::behavior
