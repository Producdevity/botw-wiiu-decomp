// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ForceFixed : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();
    void leave();

  protected:
    u8 mPrevFixedFlagA;
    u8 mPrevFixedFlagB;
    u8 mPrevFixedFlagC;
    u8 mPrevCharFixed;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForceFixed, mPrevFixedFlagA, 0x14);
        BOTW_CHECK_OFFSET(ForceFixed, mPrevFixedFlagB, 0x15);
        BOTW_CHECK_OFFSET(ForceFixed, mPrevFixedFlagC, 0x16);
        BOTW_CHECK_OFFSET(ForceFixed, mPrevCharFixed, 0x17);
    }
};
BOTW_CHECK_SIZE(ForceFixed, 0x18);

} // namespace uking::behavior
