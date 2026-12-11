// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HideLifeGage : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    be<u32> mSavedHideFlag;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HideLifeGage, mSavedHideFlag, 0x14); }
};
BOTW_CHECK_SIZE(HideLifeGage, 0x18);

} // namespace uking::behavior
