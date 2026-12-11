// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AirWallCollisionSpecify : public ksys::act::ai::Behavior {
  public:
    struct Delegate {
        gptr<const void> mVtable;
        gptr<AirWallCollisionSpecify> mObject;
        be<s16> mSlot;
        be<s16> mState;
        gptr<const void> mFn;
    };
    BOTW_CHECK_SIZE(Delegate, 0x10);

    static AirWallCollisionSpecify* construct(AirWallCollisionSpecify* self, const InitArg* arg);
    void enter();
    void loadParams();

  protected:
    Delegate mDelegate;
    be<s32> mCollisionType;
    gptr<const be<u32>> mAirWallCollision;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirWallCollisionSpecify, mDelegate, 0x14);
        BOTW_CHECK_OFFSET(AirWallCollisionSpecify, mCollisionType, 0x24);
        BOTW_CHECK_OFFSET(AirWallCollisionSpecify, mAirWallCollision, 0x28);
    }
};
BOTW_CHECK_SIZE(AirWallCollisionSpecify, 0x2c);

} // namespace uking::behavior
