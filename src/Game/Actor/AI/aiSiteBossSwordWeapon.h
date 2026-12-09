// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossSwordWeapon : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x94]{};
};
BOTW_CHECK_SIZE(SiteBossSwordWeapon, 0xb4);

} // namespace uking::ai
