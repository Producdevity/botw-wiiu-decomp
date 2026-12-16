// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class TerrorBehavior : public ksys::act::ai::Behavior {
  public:
    struct TerrorEmitter {
        gptr<void> mHandle;
        BOTW_PAD(0x04, 0x0c);
        u8 mSub[0x74];
        gptr<const void> mVtable;
    };
    BOTW_CHECK_SIZE(TerrorEmitter, 0x88);
    BOTW_CHECK_OFFSET(TerrorEmitter, mSub, 0x10);
    BOTW_CHECK_OFFSET(TerrorEmitter, mVtable, 0x84);

    static TerrorBehavior* construct(TerrorBehavior* self, const InitArg* arg);
    static void destroy(TerrorBehavior* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter();
    void leave();
    bool updateForPreDelete();

  protected:
    gptr<const be<s32>> mLevelParam;
    gptr<const be<f32>> mRadiusParam;
    BOTW_PAD(0x1c, 0x34);
    union {
        gptr<void> mTerrorEmitter;
        TerrorEmitter mEmitter;
    };

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TerrorBehavior, mLevelParam, 0x14);
        BOTW_CHECK_OFFSET(TerrorBehavior, mRadiusParam, 0x18);
        BOTW_CHECK_OFFSET(TerrorBehavior, mTerrorEmitter, 0x50);
        BOTW_CHECK_OFFSET(TerrorBehavior, mEmitter, 0x50);
    }
};
BOTW_CHECK_SIZE(TerrorBehavior, 0xd8);

} // namespace uking::behavior
