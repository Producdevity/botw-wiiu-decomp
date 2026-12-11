// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GanonNearAttackOnFloorRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mNearDist_s{};
    gptr<be<bool>> mIsCounter_d{};
    gptr<be<bool>> mIsPrevBeam_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x30, 0x4);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonNearAttackOnFloorRoot, mNearDist_s, 0x20);
        BOTW_CHECK_OFFSET(GanonNearAttackOnFloorRoot, mIsCounter_d, 0x24);
        BOTW_CHECK_OFFSET(GanonNearAttackOnFloorRoot, mIsPrevBeam_d, 0x28);
        BOTW_CHECK_OFFSET(GanonNearAttackOnFloorRoot, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(GanonNearAttackOnFloorRoot, 0x34);

} // namespace uking::ai
