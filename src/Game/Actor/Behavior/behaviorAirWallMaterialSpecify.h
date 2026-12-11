// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AirWallMaterialSpecify : public ksys::act::ai::Behavior {
  public:
    struct Delegate {
        gptr<const void> mVtable;
        gptr<AirWallMaterialSpecify> mObject;
        be<s16> mSlot;
        be<s16> mState;
        gptr<const void> mFn;
    };
    BOTW_CHECK_SIZE(Delegate, 0x10);

    static AirWallMaterialSpecify* construct(AirWallMaterialSpecify* self, const InitArg* arg);
    void enter();

  protected:
    Delegate mDelegate;
    be<s32> mMaterialType;
    BOTW_PAD(0x28, 0x04);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirWallMaterialSpecify, mDelegate, 0x14);
        BOTW_CHECK_OFFSET(AirWallMaterialSpecify, mMaterialType, 0x24);
    }
};
BOTW_CHECK_SIZE(AirWallMaterialSpecify, 0x2c);

} // namespace uking::behavior
