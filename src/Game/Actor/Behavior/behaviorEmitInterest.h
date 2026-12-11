// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class EmitInterest : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<s32>> mPriority;
    gptr<const u8> mInterestMask;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EmitInterest, mPriority, 0x14);
        BOTW_CHECK_OFFSET(EmitInterest, mInterestMask, 0x18);
    }
};
BOTW_CHECK_SIZE(EmitInterest, 0x1c);

} // namespace uking::behavior
