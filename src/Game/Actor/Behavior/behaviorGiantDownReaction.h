// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class GiantDownReaction : public ksys::act::ai::Behavior {
  public:
    static GiantDownReaction* construct(GiantDownReaction* self, const InitArg* arg);
    static void destroy(GiantDownReaction* self, u32 flags);
    void enter();
    void calc();
    void loadParams();

  protected:
    gptr<const be<s32>> mParam14;
    sead::SafeString mBaseName;
    sead::SafeString mPartNames[3];
    u8 mFlag38;
    BOTW_PAD(0x39, 3);
    be<f32> mTimer;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantDownReaction, mParam14, 0x14);
        BOTW_CHECK_OFFSET(GiantDownReaction, mBaseName, 0x18);
        BOTW_CHECK_OFFSET(GiantDownReaction, mPartNames, 0x20);
        BOTW_CHECK_OFFSET(GiantDownReaction, mFlag38, 0x38);
        BOTW_CHECK_OFFSET(GiantDownReaction, mTimer, 0x3c);
    }
};
BOTW_CHECK_SIZE(GiantDownReaction, 0x40);

} // namespace uking::behavior
