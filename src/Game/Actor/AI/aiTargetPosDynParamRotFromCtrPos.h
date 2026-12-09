// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetPosDynParamRotFromCtrPos : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool isFinished() const;
    bool isFailed() const;
};

} // namespace uking::ai
