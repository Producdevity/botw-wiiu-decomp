// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SealNoticePlayerSound : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<be<s32>> mSealCount;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SealNoticePlayerSound, mSealCount, 0x14); }
};
BOTW_CHECK_SIZE(SealNoticePlayerSound, 0x18);

} // namespace uking::behavior
