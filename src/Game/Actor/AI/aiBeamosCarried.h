// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BeamosCarried : public ksys::act::ai::Ai {
  public:
    bool updateForPreDelete();
    void leave_();

  protected:
    u8 mStatePad[0xdc]{};
};
BOTW_CHECK_SIZE(BeamosCarried, 0xfc);

} // namespace uking::ai
