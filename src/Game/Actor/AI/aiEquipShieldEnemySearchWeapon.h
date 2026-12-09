// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EquipShieldEnemySearchWeapon : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    void leave_();
};

} // namespace uking::ai
