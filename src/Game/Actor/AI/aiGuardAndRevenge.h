// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardAndRevenge : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mDrownDepth_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardAndRevenge, mDrownDepth_s, 0x20);
        BOTW_CHECK_OFFSET(GuardAndRevenge, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(GuardAndRevenge, 0x28);

} // namespace uking::ai
