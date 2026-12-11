// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class LowCeilingController : public ksys::act::ai::Behavior {
  public:
    static LowCeilingController* construct(LowCeilingController* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter();
    void calc();
    void leave();

  protected:
    gptr<const be<f32>> mChangeFrame;
    gptr<const be<f32>> mReverseFrame;
    sead::SafeString mShapeName;
    be<u32> mState24;
    be<s32> mShapeIdx;
    be<f32> mTimer;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LowCeilingController, mChangeFrame, 0x14);
        BOTW_CHECK_OFFSET(LowCeilingController, mReverseFrame, 0x18);
        BOTW_CHECK_OFFSET(LowCeilingController, mShapeName, 0x1c);
        BOTW_CHECK_OFFSET(LowCeilingController, mState24, 0x24);
        BOTW_CHECK_OFFSET(LowCeilingController, mShapeIdx, 0x28);
        BOTW_CHECK_OFFSET(LowCeilingController, mTimer, 0x2c);
    }
};
BOTW_CHECK_SIZE(LowCeilingController, 0x30);

} // namespace uking::behavior
