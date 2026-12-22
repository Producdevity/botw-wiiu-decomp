// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossActorNormalRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossActorNormalRoot* construct(PriestBossActorNormalRoot* self,
                                                const InitArg* arg);
    void leave_();
};

} // namespace uking::ai
