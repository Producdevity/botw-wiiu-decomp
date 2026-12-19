// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AssassinShooterJuniorAzitoRoot : public ksys::act::ai::Ai {
  public:
    static AssassinShooterJuniorAzitoRoot* construct(AssassinShooterJuniorAzitoRoot* self,
                                                     const InitArg* arg);
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    BOTW_PAD(0x20, 0x1b0);
};
BOTW_CHECK_SIZE(AssassinShooterJuniorAzitoRoot, 0x1d0);

} // namespace uking::ai
