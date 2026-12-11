// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AnimalAttack : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();
    void leave();

  protected:
    gptr<u8> mEnableAttack;
    be<u32> mAttackParam;
    BOTW_PAD(0x1c, 0x04);
    u8 mFlag20;
    BOTW_PAD(0x21, 3);
    gptr<void> mBody24;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalAttack, mEnableAttack, 0x14);
        BOTW_CHECK_OFFSET(AnimalAttack, mAttackParam, 0x18);
        BOTW_CHECK_OFFSET(AnimalAttack, mFlag20, 0x20);
        BOTW_CHECK_OFFSET(AnimalAttack, mBody24, 0x24);
    }
};
BOTW_CHECK_SIZE(AnimalAttack, 0x28);

} // namespace uking::behavior
