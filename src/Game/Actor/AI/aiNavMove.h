// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NavMove : public ksys::act::ai::Ai {
  public:
    bool isChangeable() const;
};

} // namespace uking::ai
