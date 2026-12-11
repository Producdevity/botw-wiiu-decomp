// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ForceDispLifeGage : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();
    void leave();

  protected:
    gptr<const u8> mIsDispOff;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForceDispLifeGage, mIsDispOff, 0x14); }
};
BOTW_CHECK_SIZE(ForceDispLifeGage, 0x18);

} // namespace uking::behavior
