// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetActorPos : public ksys::act::ai::Ai {
  public:
    bool isFinished() const;
    bool isFailed() const;
};

} // namespace uking::ai
