// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class BossBgmDamaged : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<s32>> mDieType_s;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(BossBgmDamaged, mDieType_s, 0x14); }
};
BOTW_CHECK_SIZE(BossBgmDamaged, 0x18);

} // namespace uking::behavior
