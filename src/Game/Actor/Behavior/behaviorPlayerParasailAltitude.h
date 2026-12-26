// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerParasailAltitude : public ksys::act::ai::Behavior {
  public:
    static PlayerParasailAltitude* construct(PlayerParasailAltitude* self, const InitArg* arg);
    void enter();
    void calc();
    void leave();

  protected:
    gptr<void> mRayCast;
    be<f32> mAltitude;
    BOTW_PAD(0x1c, 0x0c);
    be<s32> mCounter;
    u8 mIsActive;
    BOTW_PAD(0x2d, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerParasailAltitude, mRayCast, 0x14);
        BOTW_CHECK_OFFSET(PlayerParasailAltitude, mAltitude, 0x18);
        BOTW_CHECK_OFFSET(PlayerParasailAltitude, mCounter, 0x28);
        BOTW_CHECK_OFFSET(PlayerParasailAltitude, mIsActive, 0x2c);
    }
};
BOTW_CHECK_SIZE(PlayerParasailAltitude, 0x30);

} // namespace uking::behavior
