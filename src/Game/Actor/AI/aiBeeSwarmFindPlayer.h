// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BeeSwarmFindPlayer : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x9c]{};
};
BOTW_CHECK_SIZE(BeeSwarmFindPlayer, 0xbc);

} // namespace uking::ai
