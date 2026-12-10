// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"

namespace uking::behavior {

class CanRideAnimalTerror : public TerrorBehavior {
  public:
    static CanRideAnimalTerror* construct(CanRideAnimalTerror* self, const InitArg* arg);
    static void destroy(CanRideAnimalTerror* self, u32 flags);
    void enter();
    void calc();
    void loadParams();
    bool updateForPreDelete();

  protected:
    gptr<const be<s32>> mLevelForRiddenPlayer;
    be<f32> mTimer0;
    be<f32> mTimer1;
    be<f32> mTimer2;
    u8 mFlagE8;
    BOTW_PAD(0xe9, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CanRideAnimalTerror, mLevelForRiddenPlayer, 0xd8);
        BOTW_CHECK_OFFSET(CanRideAnimalTerror, mTimer0, 0xdc);
        BOTW_CHECK_OFFSET(CanRideAnimalTerror, mTimer1, 0xe0);
        BOTW_CHECK_OFFSET(CanRideAnimalTerror, mTimer2, 0xe4);
    }
};
BOTW_CHECK_SIZE(CanRideAnimalTerror, 0xec);

} // namespace uking::behavior
