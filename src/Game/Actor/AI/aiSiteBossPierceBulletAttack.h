// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossPierceBulletAttack : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
};

} // namespace uking::ai
