// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossShadowCloneEnemyRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossShadowCloneEnemyRoot* construct(PriestBossShadowCloneEnemyRoot* self,
                                                     const InitArg* arg);
    void loadParams_();
    bool init_(sead::Heap* heap);
};

} // namespace uking::ai
