// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DynTargetStoneShootEnemyBattle : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool isChangeable() const;

  protected:
    u8 mStatePad[0x40]{};
};
BOTW_CHECK_SIZE(DynTargetStoneShootEnemyBattle, 0x60);

} // namespace uking::ai
