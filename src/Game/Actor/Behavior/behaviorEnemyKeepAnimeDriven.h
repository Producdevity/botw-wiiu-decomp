// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class EnemyKeepAnimeDriven : public ksys::act::ai::Behavior {
  public:
    void leave();

  protected:
    BOTW_PAD(0x14, 0x08);
    u8 mIsActive;
    BOTW_PAD(0x1d, 3);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EnemyKeepAnimeDriven, mIsActive, 0x1c); }
};
BOTW_CHECK_SIZE(EnemyKeepAnimeDriven, 0x20);

} // namespace uking::behavior
