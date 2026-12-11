// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SignalControl : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<s32>> mTiming;
    gptr<const u8> mSignalOn;
    gptr<const u8> mResetOnLeave;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SignalControl, mTiming, 0x14);
        BOTW_CHECK_OFFSET(SignalControl, mSignalOn, 0x18);
        BOTW_CHECK_OFFSET(SignalControl, mResetOnLeave, 0x1c);
    }
};
BOTW_CHECK_SIZE(SignalControl, 0x20);

} // namespace uking::behavior
