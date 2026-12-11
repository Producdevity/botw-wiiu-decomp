// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class LeaderDistanceSelector : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mBoundaryDistance_s{};
    gptr<const be<f32>> mOverlapDistance_s{};
    gptr<ksys::act::BaseProcLink> mLeaderActor_d{};
    be<f32> mBoundaryDistSq{};
    be<f32> mOverlapDistSq{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LeaderDistanceSelector, mBoundaryDistance_s, 0x20);
        BOTW_CHECK_OFFSET(LeaderDistanceSelector, mOverlapDistance_s, 0x24);
        BOTW_CHECK_OFFSET(LeaderDistanceSelector, mLeaderActor_d, 0x28);
        BOTW_CHECK_OFFSET(LeaderDistanceSelector, mBoundaryDistSq, 0x2c);
        BOTW_CHECK_OFFSET(LeaderDistanceSelector, mOverlapDistSq, 0x30);
    }
};
BOTW_CHECK_SIZE(LeaderDistanceSelector, 0x34);

} // namespace uking::ai
