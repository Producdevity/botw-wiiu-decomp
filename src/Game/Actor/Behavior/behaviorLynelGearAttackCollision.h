// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class LynelGearAttackCollision : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    BOTW_PAD(0x14, 0x2c);
    be<f32> mParam40;
    be<f32> mParam44;
    be<f32> mParam48;
    be<u32> mState;
    u8 mActive;
    BOTW_PAD(0x51, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelGearAttackCollision, mParam40, 0x40);
        BOTW_CHECK_OFFSET(LynelGearAttackCollision, mParam44, 0x44);
        BOTW_CHECK_OFFSET(LynelGearAttackCollision, mParam48, 0x48);
        BOTW_CHECK_OFFSET(LynelGearAttackCollision, mState, 0x4c);
        BOTW_CHECK_OFFSET(LynelGearAttackCollision, mActive, 0x50);
    }
};
BOTW_CHECK_SIZE(LynelGearAttackCollision, 0x54);

} // namespace uking::behavior
