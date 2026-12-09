// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class HorseRideShooterFindPlayer : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0xa4]{};
};
BOTW_CHECK_SIZE(HorseRideShooterFindPlayer, 0xc4);

} // namespace uking::ai
