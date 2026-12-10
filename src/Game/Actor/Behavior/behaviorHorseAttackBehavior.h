// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HorseAttackBehavior : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    BOTW_PAD(0x14, 0x90);
    be<u32> mAttackState;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HorseAttackBehavior, mAttackState, 0xa4); }
};
BOTW_CHECK_SIZE(HorseAttackBehavior, 0xa8);

} // namespace uking::behavior
