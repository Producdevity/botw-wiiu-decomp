// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AnimalAttack : public ksys::act::ai::Behavior {
  public:
    void calc();
    void leave();

  protected:
    gptr<u8> mEnableAttack;
    be<u32> mAttackParam;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalAttack, mEnableAttack, 0x14);
        BOTW_CHECK_OFFSET(AnimalAttack, mAttackParam, 0x18);
    }
};
BOTW_CHECK_SIZE(AnimalAttack, 0x1c);

} // namespace uking::behavior
