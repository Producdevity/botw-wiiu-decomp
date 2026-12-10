// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"

namespace uking::behavior {

class CanRideAnimalTerror : public TerrorBehavior {
  public:
    static void destroy(CanRideAnimalTerror* self, u32 flags);
    void enter();
    void calc();
    void loadParams();
    bool updateForPreDelete();

  protected:
    BOTW_PAD(0x54, 0x84);
    gptr<const be<s32>> mLevelForRiddenPlayer;
    be<f32> mTimer0;
    be<f32> mTimer1;
    be<f32> mTimer2;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CanRideAnimalTerror, mLevelForRiddenPlayer, 0xd8);
        BOTW_CHECK_OFFSET(CanRideAnimalTerror, mTimer0, 0xdc);
        BOTW_CHECK_OFFSET(CanRideAnimalTerror, mTimer1, 0xe0);
        BOTW_CHECK_OFFSET(CanRideAnimalTerror, mTimer2, 0xe4);
    }
};
BOTW_CHECK_SIZE(CanRideAnimalTerror, 0xe8);

} // namespace uking::behavior
