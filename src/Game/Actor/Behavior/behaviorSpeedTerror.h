// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SpeedTerror : public ksys::act::ai::Behavior {
  public:
    struct TerrorEmitter {
        be<u32> mHandle;
        BOTW_PAD(0x04, 0x0c);
        u8 mSub[0x74];
        gptr<const void> mVtable;
    };
    BOTW_CHECK_SIZE(TerrorEmitter, 0x88);
    BOTW_CHECK_OFFSET(TerrorEmitter, mSub, 0x10);
    BOTW_CHECK_OFFSET(TerrorEmitter, mVtable, 0x84);

    static SpeedTerror* construct(SpeedTerror* self, const InitArg* arg);
    static void destroy(SpeedTerror* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter();
    void calc();
    void leave();

  protected:
    union {
        be<u32> mTerrorHandle;
        TerrorEmitter mEmitter;
    };
    gptr<const be<s32>> mLevelParam;
    gptr<const be<f32>> mRadiusParam;
    gptr<const be<f32>> mStartSpeed;
    gptr<const be<f32>> mEndSpeed;
    be<u32> mExtraParams[12];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SpeedTerror, mTerrorHandle, 0x14);
        BOTW_CHECK_OFFSET(SpeedTerror, mEmitter, 0x14);
        BOTW_CHECK_OFFSET(SpeedTerror, mLevelParam, 0x9c);
        BOTW_CHECK_OFFSET(SpeedTerror, mRadiusParam, 0xa0);
        BOTW_CHECK_OFFSET(SpeedTerror, mStartSpeed, 0xa4);
        BOTW_CHECK_OFFSET(SpeedTerror, mEndSpeed, 0xa8);
    }
};
BOTW_CHECK_SIZE(SpeedTerror, 0xdc);

} // namespace uking::behavior
