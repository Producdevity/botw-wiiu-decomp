// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianBezierRailMove : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x58]{};
};
BOTW_CHECK_SIZE(GuardianBezierRailMove, 0x78);

} // namespace uking::ai
