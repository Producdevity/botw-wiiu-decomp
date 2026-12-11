// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GuardTgtControl : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();
    void leave();

  protected:
    gptr<const char> mTargetNamePtr;
    gptr<const be<u32>> mTargetNameVtable;
    u8 mIsActive;
    BOTW_PAD(0x1d, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardTgtControl, mTargetNamePtr, 0x14);
        BOTW_CHECK_OFFSET(GuardTgtControl, mTargetNameVtable, 0x18);
        BOTW_CHECK_OFFSET(GuardTgtControl, mIsActive, 0x1c);
    }
};
BOTW_CHECK_SIZE(GuardTgtControl, 0x20);

} // namespace uking::behavior
