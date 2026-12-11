// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class SimpleAtvUnitOpenSimpleDialog : public ksys::act::ai::Behavior {
  public:
    static SimpleAtvUnitOpenSimpleDialog* construct(SimpleAtvUnitOpenSimpleDialog* self,
                                                    const InitArg* arg);
    static void destroy(SimpleAtvUnitOpenSimpleDialog* self, u32 flags);
    bool init_(void* heap);
    void enter();
    void calc();
    bool updateForPreDelete();

  protected:
    gptr<void> mParams[5];
    sead::SafeString mStrA;
    sead::SafeString mStrB;
    be<u32> mState38;
    gptr<gptr<void>> mAtvUnitHolder;
    be<f32> mWaitTimer;
    u8 mIsReady;
    u8 mIsOpened;
    BOTW_PAD(0x46, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mParams, 0x14);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mStrA, 0x28);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mStrB, 0x30);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mState38, 0x38);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mAtvUnitHolder, 0x3c);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mWaitTimer, 0x40);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mIsReady, 0x44);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenSimpleDialog, mIsOpened, 0x45);
    }
};
BOTW_CHECK_SIZE(SimpleAtvUnitOpenSimpleDialog, 0x48);

} // namespace uking::behavior
