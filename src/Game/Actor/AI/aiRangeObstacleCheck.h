// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RangeObstacleCheck : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mRangeDist_s{};
    gptr<const be<f32>> mHeightMin_s{};
    gptr<const be<f32>> mHeightMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x34, 0xc);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RangeObstacleCheck, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(RangeObstacleCheck, mRangeDist_s, 0x24);
        BOTW_CHECK_OFFSET(RangeObstacleCheck, mHeightMin_s, 0x28);
        BOTW_CHECK_OFFSET(RangeObstacleCheck, mHeightMax_s, 0x2c);
        BOTW_CHECK_OFFSET(RangeObstacleCheck, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(RangeObstacleCheck, 0x40);

} // namespace uking::ai
