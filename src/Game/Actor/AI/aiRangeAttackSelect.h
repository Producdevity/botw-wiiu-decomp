// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RangeAttackSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool isFinished() const;
    bool isFailed() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mRangeDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<bool>> mIsIgnoreSmallHit_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RangeAttackSelect, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(RangeAttackSelect, mRangeDist_s, 0x24);
        BOTW_CHECK_OFFSET(RangeAttackSelect, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(RangeAttackSelect, mIsIgnoreSmallHit_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(RangeAttackSelect, 0x30);

} // namespace uking::ai
