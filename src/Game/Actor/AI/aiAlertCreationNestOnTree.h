// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AlertCreationNestOnTree : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x138]{};
    gptr<const be<s32>> mCreateIntervalTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AlertCreationNestOnTree, mCreateIntervalTime_s, 0x158);
    }
};
BOTW_CHECK_SIZE(AlertCreationNestOnTree, 0x15c);

} // namespace uking::ai
