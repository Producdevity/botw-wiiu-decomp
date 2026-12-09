// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TiredDistSelect : public ksys::act::ai::Ai {
  public:
    bool isFinished() const;
    bool isFailed() const;
    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x10]{};
};
BOTW_CHECK_SIZE(TiredDistSelect, 0x30);

} // namespace uking::ai
