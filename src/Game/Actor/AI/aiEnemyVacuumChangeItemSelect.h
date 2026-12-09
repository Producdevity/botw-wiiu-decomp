// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyVacuumChangeItemSelect : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool isFinished() const;
    bool isFailed() const;

    void loadParams_();

  protected:
    u8 mStatePad[0x28]{};
};
BOTW_CHECK_SIZE(EnemyVacuumChangeItemSelect, 0x48);

} // namespace uking::ai
