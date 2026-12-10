// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class FadeLeaf : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);

  protected:
    BOTW_PAD(0x14, 8);
    be<s32> mLeafIndices[6];

    static void checkOffsets_() { BOTW_CHECK_OFFSET(FadeLeaf, mLeafIndices, 0x1c); }
};
BOTW_CHECK_SIZE(FadeLeaf, 0x34);

} // namespace uking::behavior
