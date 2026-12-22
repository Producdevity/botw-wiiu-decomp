// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GiantWeaponGrabAS : public ksys::act::ai::Behavior {
  public:
    static GiantWeaponGrabAS* construct(GiantWeaponGrabAS* self, const InitArg* arg);
    static void destroy(GiantWeaponGrabAS* self, u32 flags);
    void enter();
    void calc();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x58);
    u8 mIsGrabbing;
    u8 mFlag6d;
    BOTW_PAD(0x6e, 2);
    gptr<gptr<void>> mUnitHolder;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mIsGrabbing, 0x6c);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mFlag6d, 0x6d);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mUnitHolder, 0x70);
    }
};
BOTW_CHECK_SIZE(GiantWeaponGrabAS, 0x74);

} // namespace uking::behavior
