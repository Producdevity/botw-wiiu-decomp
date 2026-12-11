// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerEmitInterest : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<s32>> mNormalLevel;
    gptr<const be<s32>> mQuietLevel;
    gptr<const u8> mInterestFlag;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerEmitInterest, mNormalLevel, 0x14);
        BOTW_CHECK_OFFSET(PlayerEmitInterest, mQuietLevel, 0x18);
        BOTW_CHECK_OFFSET(PlayerEmitInterest, mInterestFlag, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerEmitInterest, 0x20);

} // namespace uking::behavior
