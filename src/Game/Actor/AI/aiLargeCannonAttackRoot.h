// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LargeCannonAttackRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    gptr<const be<f32>> mAttackWaitTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LargeCannonAttackRoot, mAttackWaitTime_s, 0x20);
    }
};
BOTW_CHECK_SIZE(LargeCannonAttackRoot, 0x24);

} // namespace uking::ai
