// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BeeSwarmRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x118]{};
};
BOTW_CHECK_SIZE(BeeSwarmRoot, 0x138);

} // namespace uking::ai
