// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DistanceLostCheck : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool isFailed() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFinished() const;

  protected:
    gptr<const be<s32>> mLostTimer_s{};
    gptr<const be<s32>> mAddAwarenessRangeType_s{};
    gptr<const be<f32>> mLostRange_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DistanceLostCheck, mLostTimer_s, 0x20);
        BOTW_CHECK_OFFSET(DistanceLostCheck, mAddAwarenessRangeType_s, 0x24);
        BOTW_CHECK_OFFSET(DistanceLostCheck, mLostRange_s, 0x28);
        BOTW_CHECK_OFFSET(DistanceLostCheck, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(DistanceLostCheck, 0x30);

} // namespace uking::ai
