// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AirWallCollisionSpecify : public ksys::act::ai::Behavior {
  public:
    void enter();
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x10);
    be<s32> mCollisionType;
    gptr<const be<u32>> mAirWallCollision;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirWallCollisionSpecify, mCollisionType, 0x24);
        BOTW_CHECK_OFFSET(AirWallCollisionSpecify, mAirWallCollision, 0x28);
    }
};
BOTW_CHECK_SIZE(AirWallCollisionSpecify, 0x2c);

} // namespace uking::behavior
