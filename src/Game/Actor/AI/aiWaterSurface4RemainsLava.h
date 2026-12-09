// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WaterSurface4RemainsLava : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x48]{};
};
BOTW_CHECK_SIZE(WaterSurface4RemainsLava, 0x68);

} // namespace uking::ai
