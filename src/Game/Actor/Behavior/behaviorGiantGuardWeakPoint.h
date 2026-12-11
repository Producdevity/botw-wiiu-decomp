// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GiantGuardWeakPoint : public ksys::act::ai::Behavior {
  public:
    static void destroy(GiantGuardWeakPoint* self, u32 flags);
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const be<s32>> mTimerParam;
    BOTW_PAD(0x1c, 0x38);
    be<u32> mGuardState;
    BOTW_PAD(0x58, 0x48);
    be<f32> mTimerA;
    be<f32> mTimerB;
    be<f32> mTimerC;
    u8 mFlagAC;
    u8 mFlagAD;
    BOTW_PAD(0xae, 2);
    gptr<gptr<void>> mUnitHolder;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mTimerParam, 0x18);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mGuardState, 0x54);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mTimerA, 0xa0);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mTimerB, 0xa4);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mTimerC, 0xa8);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mFlagAC, 0xac);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mFlagAD, 0xad);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mUnitHolder, 0xb0);
    }
};
BOTW_CHECK_SIZE(GiantGuardWeakPoint, 0xb4);

} // namespace uking::behavior
