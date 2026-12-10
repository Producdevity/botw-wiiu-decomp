// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class GiantDownReaction : public ksys::act::ai::Behavior {
  public:
    static void destroy(GiantDownReaction* self, u32 flags);
    void enter();

  protected:
    BOTW_PAD(0x14, 0x0c);
    sead::SafeString mPartNames[3];
    u8 mFlag38;
    BOTW_PAD(0x39, 3);
    be<f32> mTimer;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantDownReaction, mPartNames, 0x20);
        BOTW_CHECK_OFFSET(GiantDownReaction, mFlag38, 0x38);
        BOTW_CHECK_OFFSET(GiantDownReaction, mTimer, 0x3c);
    }
};
BOTW_CHECK_SIZE(GiantDownReaction, 0x40);

} // namespace uking::behavior
