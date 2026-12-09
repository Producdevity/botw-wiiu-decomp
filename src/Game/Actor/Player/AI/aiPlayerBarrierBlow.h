// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PlayerBarrierBlow : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    gptr<const be<f32>> mBlowRagdollTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerBarrierBlow, mBlowRagdollTime_s, 0x20); }
};
BOTW_CHECK_SIZE(PlayerBarrierBlow, 0x24);

} // namespace uking::ai
