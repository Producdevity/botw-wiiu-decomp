// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RangeLineReachSelectTwoAction : public ksys::act::ai::Ai {
  public:
    bool isFinished() const;
    bool isFailed() const;
    bool init_(sead::Heap* heap);
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x1c]{};
};
BOTW_CHECK_SIZE(RangeLineReachSelectTwoAction, 0x3c);

} // namespace uking::ai
