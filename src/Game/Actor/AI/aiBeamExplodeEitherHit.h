// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BeamExplodeEitherHit : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x14]{};
};
BOTW_CHECK_SIZE(BeamExplodeEitherHit, 0x34);

} // namespace uking::ai
