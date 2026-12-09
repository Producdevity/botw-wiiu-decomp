// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianMiniFindPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();
};

} // namespace uking::ai
