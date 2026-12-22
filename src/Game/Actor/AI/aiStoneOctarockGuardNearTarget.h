// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class StoneOctarockGuardNearTarget : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    u8 mStatePad[0x4c]{};
};
BOTW_CHECK_SIZE(StoneOctarockGuardNearTarget, 0x6c);

} // namespace uking::ai
