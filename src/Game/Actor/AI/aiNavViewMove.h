// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NavViewMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool isFinished() const;
    bool isFailed() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mSubsAngle_s{};
    gptr<const be<bool>> mCheckOnce_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x2c, 0x10);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NavViewMove, mSubsAngle_s, 0x20);
        BOTW_CHECK_OFFSET(NavViewMove, mCheckOnce_s, 0x24);
        BOTW_CHECK_OFFSET(NavViewMove, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(NavViewMove, 0x3c);

} // namespace uking::ai
