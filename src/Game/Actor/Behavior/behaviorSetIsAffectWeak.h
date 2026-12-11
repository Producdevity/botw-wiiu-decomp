// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetIsAffectWeak : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const u8> mIsAffectWeak;
    u8 mPrevValue;
    BOTW_PAD(0x19, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetIsAffectWeak, mIsAffectWeak, 0x14);
        BOTW_CHECK_OFFSET(SetIsAffectWeak, mPrevValue, 0x18);
    }
};
BOTW_CHECK_SIZE(SetIsAffectWeak, 0x1c);

} // namespace uking::behavior
