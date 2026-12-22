// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ForestGiantFindPlayer : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    void leave_();
};

} // namespace uking::ai
