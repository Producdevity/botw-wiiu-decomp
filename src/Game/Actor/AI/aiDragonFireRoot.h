// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DragonFireRoot : public ksys::act::ai::Ai {
  public:
    bool reenter_(ksys::act::ai::ActionBase* other);
    void loadParams_();
    void leave_();
};

} // namespace uking::ai
