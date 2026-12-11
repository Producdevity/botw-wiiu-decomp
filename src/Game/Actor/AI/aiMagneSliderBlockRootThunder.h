// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class MagneSliderBlockRootThunder : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    BOTW_PAD(0x20, 0x44);
    gptr<void> mConstraint{};
    be<u32> mSub68{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MagneSliderBlockRootThunder, mConstraint, 0x64);
        BOTW_CHECK_OFFSET(MagneSliderBlockRootThunder, mSub68, 0x68);
    }
};
BOTW_CHECK_SIZE(MagneSliderBlockRootThunder, 0x6c);

} // namespace uking::ai
