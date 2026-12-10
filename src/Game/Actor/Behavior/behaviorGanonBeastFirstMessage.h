// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GanonBeastFirstMessage : public ksys::act::ai::Behavior {
  public:
    void leave();

  protected:
    BOTW_PAD(0x14, 0x10);
    gptr<const u8> mResetOnLeaveParam;
    BOTW_PAD(0x28, 0x20);
    gptr<be<s32>> mMessageCounter;
    BOTW_PAD(0x4c, 0x10);
    be<s32> mState;
    u8 mIsActive;
    BOTW_PAD(0x61, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mResetOnLeaveParam, 0x24);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mMessageCounter, 0x48);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mState, 0x5c);
        BOTW_CHECK_OFFSET(GanonBeastFirstMessage, mIsActive, 0x60);
    }
};
BOTW_CHECK_SIZE(GanonBeastFirstMessage, 0x64);

} // namespace uking::behavior
