// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetLocalBoneOffsetRandom : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x18);
    be<u32> mBoneOffsetNode;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mBoneOffsetNode, 0x2c);
    }
};

} // namespace uking::behavior
