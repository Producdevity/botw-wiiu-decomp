// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class SandwormTeraPach : public ksys::act::ai::Behavior {
  public:
    static SandwormTeraPach* construct(SandwormTeraPach* self, const InitArg* arg);
    static void destroy(SandwormTeraPach* self, u32 flags);
    void enter();
    void calc();

  protected:
    sead::SafeString mBoneName;
    u8 mState[0x20];
    be<f32> mRate;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormTeraPach, mBoneName, 0x14);
        BOTW_CHECK_OFFSET(SandwormTeraPach, mState, 0x1c);
        BOTW_CHECK_OFFSET(SandwormTeraPach, mRate, 0x3c);
    }
};
BOTW_CHECK_SIZE(SandwormTeraPach, 0x40);

} // namespace uking::behavior
