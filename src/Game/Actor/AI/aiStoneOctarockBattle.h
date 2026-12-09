// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class StoneOctarockBattle : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool isChangeable() const;

    void loadParams_();

  protected:
    u8 mStatePad[0x50]{};
};
BOTW_CHECK_SIZE(StoneOctarockBattle, 0x70);

} // namespace uking::ai
