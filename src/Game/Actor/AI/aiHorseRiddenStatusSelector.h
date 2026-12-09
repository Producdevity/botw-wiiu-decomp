// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class HorseRiddenStatusSelector : public ksys::act::ai::Ai {
  public:
    bool isFailed() const;
    bool isFinished() const;
};

} // namespace uking::ai
