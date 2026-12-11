// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AssassinMiddleAzitoDlcRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
};

} // namespace uking::ai
