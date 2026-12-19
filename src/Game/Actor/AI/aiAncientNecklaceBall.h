// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AncientNecklaceBall : public ksys::act::ai::Ai {
  public:
    static AncientNecklaceBall* construct(AncientNecklaceBall* self, const InitArg* arg);
};

} // namespace uking::ai
