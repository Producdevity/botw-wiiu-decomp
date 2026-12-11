// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class HorseAttackBehavior : public ksys::act::ai::Behavior {
  public:
    static void destroy(HorseAttackBehavior* self, u32 flags);
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const u8> mRemoveBodyOnLeave;
    sead::SafeString mAttackBodyName;
    u8 mTracker0[0x20];
    u8 mTracker1[0x20];
    u8 mTracker2[0x20];
    u8 mTracker3[0x20];
    be<u32> mAttackState;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mRemoveBodyOnLeave, 0x18);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mAttackBodyName, 0x1c);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mTracker0, 0x24);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mTracker1, 0x44);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mTracker2, 0x64);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mTracker3, 0x84);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mAttackState, 0xa4);
    }
};
BOTW_CHECK_SIZE(HorseAttackBehavior, 0xa8);

} // namespace uking::behavior
