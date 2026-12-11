// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class FadeLeaf : public ksys::act::ai::Behavior {
  public:
    static FadeLeaf* construct(FadeLeaf* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter();

  protected:
    gptr<void> mParam0;
    gptr<void> mParam1;
    be<s32> mLeafIndices[6];
    be<f32> mRate;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FadeLeaf, mParam0, 0x14);
        BOTW_CHECK_OFFSET(FadeLeaf, mParam1, 0x18);
        BOTW_CHECK_OFFSET(FadeLeaf, mLeafIndices, 0x1c);
        BOTW_CHECK_OFFSET(FadeLeaf, mRate, 0x34);
    }
};
BOTW_CHECK_SIZE(FadeLeaf, 0x38);

} // namespace uking::behavior
