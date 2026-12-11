// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NeckRotateToPlayerAndNPC : public ksys::act::ai::Behavior {
  public:
    static NeckRotateToPlayerAndNPC* construct(NeckRotateToPlayerAndNPC* self, const InitArg* arg);
    static void destroy(NeckRotateToPlayerAndNPC* self, u32 flags);
    void enter();
    void calc();
    void leave();

  protected:
    gptr<const be<s32>> mIntervalParam;
    gptr<void> mParam18;
    gptr<void> mParam1c;
    gptr<void> mParam20;
    be<u32> mTargetHandle;
    BOTW_PAD(0x28, 0x08);
    be<f32> mTimerA;
    be<f32> mTimerB;
    be<f32> mTimerC;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NeckRotateToPlayerAndNPC, mIntervalParam, 0x14);
        BOTW_CHECK_OFFSET(NeckRotateToPlayerAndNPC, mTargetHandle, 0x24);
        BOTW_CHECK_OFFSET(NeckRotateToPlayerAndNPC, mTimerA, 0x30);
        BOTW_CHECK_OFFSET(NeckRotateToPlayerAndNPC, mTimerB, 0x34);
        BOTW_CHECK_OFFSET(NeckRotateToPlayerAndNPC, mTimerC, 0x38);
    }
};
BOTW_CHECK_SIZE(NeckRotateToPlayerAndNPC, 0x3c);

} // namespace uking::behavior
