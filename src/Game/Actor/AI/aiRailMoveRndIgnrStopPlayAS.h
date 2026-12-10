// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RailMoveRndIgnrStopPlayAS : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x5c]{};
};
BOTW_CHECK_SIZE(RailMoveRndIgnrStopPlayAS, 0x7c);

} // namespace uking::ai
