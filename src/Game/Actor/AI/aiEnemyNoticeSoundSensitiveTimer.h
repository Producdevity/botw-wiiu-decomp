// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyNoticeSoundSensitiveTimer : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
};

} // namespace uking::ai
