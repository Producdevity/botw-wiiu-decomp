// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CharacterControllerFormChange : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);
    void enter();
    void leave();

  protected:
    gptr<const be<u32>> mFormTypeParam;
    gptr<const u8> mResetOnLeave;
    be<u32> mPrevFormIdx;
    be<s32> mTargetFormIdx;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CharacterControllerFormChange, mFormTypeParam, 0x14);
        BOTW_CHECK_OFFSET(CharacterControllerFormChange, mResetOnLeave, 0x18);
        BOTW_CHECK_OFFSET(CharacterControllerFormChange, mPrevFormIdx, 0x1c);
        BOTW_CHECK_OFFSET(CharacterControllerFormChange, mTargetFormIdx, 0x20);
    }
};
BOTW_CHECK_SIZE(CharacterControllerFormChange, 0x24);

} // namespace uking::behavior
