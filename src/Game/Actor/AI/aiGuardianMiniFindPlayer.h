// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianMiniFindPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    // Members of ai::LandHumEnemyFindPlayer.
    u8 mBasePad[0xfc];
};
BOTW_CHECK_SIZE(GuardianMiniFindPlayer, 0x11c);

} // namespace uking::ai
