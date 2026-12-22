// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GiantGuardWeakPoint : public ksys::act::ai::Behavior {
  public:
    static GiantGuardWeakPoint* construct(GiantGuardWeakPoint* self, const InitArg* arg);
    static void destroy(GiantGuardWeakPoint* self, u32 flags);
    bool init_(void* heap);
    void enter();
    void calc();
    void leave();

  protected:
    gptr<const be<u32>> mParam14;
    gptr<const be<s32>> mTimerParam;
    BOTW_PAD(0x1c, 0x0c);
    u8 mParam28[0x08];
    u8 mParam30[0x08];
    u8 mParam38[0x08];
    u8 mParam40[0x08];
    u8 mParam48[0x08];
    gptr<gptr<void>> mParam50;
    be<u32> mGuardState;
    BOTW_PAD(0x58, 0x04);
    be<s32> mGuardSubState;
    BOTW_PAD(0x60, 0x40);
    be<f32> mTimerA;
    be<f32> mTimerB;
    be<f32> mTimerC;
    u8 mFlagAC;
    u8 mFlagAD;
    BOTW_PAD(0xae, 2);
    gptr<gptr<void>> mUnitHolder;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mParam14, 0x14);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mTimerParam, 0x18);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mParam28, 0x28);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mParam30, 0x30);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mParam38, 0x38);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mParam40, 0x40);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mParam48, 0x48);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mParam50, 0x50);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mGuardState, 0x54);
        BOTW_CHECK_OFFSET(GiantGuardWeakPoint, mGuardSubState, 0x5c);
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
