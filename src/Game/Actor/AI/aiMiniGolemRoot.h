// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MiniGolemRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x1ac]{};
    gptr<be<bool>> mIsAllowReactionLift_a{};
    gptr<const be<s32>> mLiftDeadTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MiniGolemRoot, mIsAllowReactionLift_a, 0x1cc);
        BOTW_CHECK_OFFSET(MiniGolemRoot, mLiftDeadTime_s, 0x1d0);
    }
};
BOTW_CHECK_SIZE(MiniGolemRoot, 0x1d4);

} // namespace uking::ai
