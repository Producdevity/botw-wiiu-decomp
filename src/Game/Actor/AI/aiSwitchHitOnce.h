// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SwitchHitOnce : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0xc]{};
};
BOTW_CHECK_SIZE(SwitchHitOnce, 0x2c);

} // namespace uking::ai
