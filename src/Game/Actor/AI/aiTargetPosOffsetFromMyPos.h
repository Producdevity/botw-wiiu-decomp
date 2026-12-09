// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetPosOffsetFromMyPos : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool isFinished() const;
    bool isFailed() const;

  protected:
    u8 mStatePad[0x1c]{};
};
BOTW_CHECK_SIZE(TargetPosOffsetFromMyPos, 0x3c);

} // namespace uking::ai
