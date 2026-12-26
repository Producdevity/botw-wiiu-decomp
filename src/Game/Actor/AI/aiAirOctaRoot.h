// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AirOctaRoot : public ksys::act::ai::Ai {
  public:
    void leave_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    u8 mStatePad[0x8]{};
};
BOTW_CHECK_SIZE(AirOctaRoot, 0x28);

} // namespace uking::ai
