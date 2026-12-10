// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HitIceBlockBreak : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    BOTW_PAD(0x14, 8);
    gptr<void> mIceBlock;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HitIceBlockBreak, mIceBlock, 0x1c); }
};
BOTW_CHECK_SIZE(HitIceBlockBreak, 0x20);

} // namespace uking::behavior
