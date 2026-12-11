// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class MagneShaftRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    BOTW_PAD(0x20, 0x44);
    gptr<void> mConstraint{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(MagneShaftRoot, mConstraint, 0x64); }
};
BOTW_CHECK_SIZE(MagneShaftRoot, 0x68);

} // namespace uking::ai
