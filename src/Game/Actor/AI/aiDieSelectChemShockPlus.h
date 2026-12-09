// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DieSelectChemShockPlus : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();
};
BOTW_CHECK_SIZE(DieSelectChemShockPlus, 0x20);

} // namespace uking::ai
