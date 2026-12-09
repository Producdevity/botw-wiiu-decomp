// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SandwormRNormal : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x29c]{};
};
BOTW_CHECK_SIZE(SandwormRNormal, 0x2bc);

} // namespace uking::ai
