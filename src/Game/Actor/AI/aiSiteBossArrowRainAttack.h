// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossArrowRainAttack : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool init_(sead::Heap* heap);
};

} // namespace uking::ai
