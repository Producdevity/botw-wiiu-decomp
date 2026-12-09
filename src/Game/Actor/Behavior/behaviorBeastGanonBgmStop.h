// Verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class BeastGanonBgmStop : public ksys::act::ai::Behavior {
  public:
    void enter();
};
BOTW_CHECK_SIZE(BeastGanonBgmStop, 0x14);

} // namespace uking::behavior
