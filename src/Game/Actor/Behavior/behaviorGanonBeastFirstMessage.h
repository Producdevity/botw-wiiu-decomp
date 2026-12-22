// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class GanonBeastFirstMessage : public ksys::act::ai::Behavior {
  public:
    static GanonBeastFirstMessage* construct(GanonBeastFirstMessage* self, const InitArg* arg);
    static void destroy(GanonBeastFirstMessage* self, u32 flags);
    bool init_(void* heap);
    void enter();
    void calc();
    void leave();

  protected:
    gptr<void> mParams[4];
    gptr<const u8> mResetOnLeaveParam;
    sead::SafeString mStrings[4];
    gptr<be<s32>> mMessageCounter;
    gptr<void> mParam4c;
    gptr<gptr<void>> mAtvUnitHolder;
    be<f32> mFloat54;
    be<u32> mInt58;
    be<s32> mState;
    u8 mIsActive;
    BOTW_PAD(0x61, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mParams, 0x14);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mResetOnLeaveParam, 0x24);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mStrings, 0x28);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mMessageCounter, 0x48);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mParam4c, 0x4c);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mAtvUnitHolder, 0x50);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mFloat54, 0x54);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mInt58, 0x58);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mState, 0x5c);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mIsActive, 0x60);
    }
};
BOTW_CHECK_SIZE(GanonBeastFirstMessage, 0x64);

} // namespace uking::behavior
