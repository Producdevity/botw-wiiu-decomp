// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetLocalBoneOffsetRandom : public ksys::act::ai::Behavior {
  public:
    static void destroy(SetLocalBoneOffsetRandom* self, u32 flags);
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x18);
    be<u32> mBoneOffsetNode;
    BOTW_PAD(0x30, 0x14);
    be<u32> mBoneName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mBoneOffsetNode, 0x2c);
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mBoneName, 0x44);
    }
};

} // namespace uking::behavior
