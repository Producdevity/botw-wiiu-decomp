// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRideEnemyNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x284]{};
    gptr<const be<f32>> mSightAwarenessScale_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideEnemyNormal, mSightAwarenessScale_s, 0x2a4);
    }
};
BOTW_CHECK_SIZE(HorseRideEnemyNormal, 0x2a8);

} // namespace uking::ai
