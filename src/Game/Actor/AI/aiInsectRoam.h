// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class InsectRoam : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mTerritoryRadius_s{};
    gptr<const be<f32>> mTerritoryRadiusRnd_s{};
    gptr<const be<f32>> mMoveDist_s{};
    gptr<const be<f32>> mWaitTime_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    u8 mFlag34{};
    u8 mPad35[0x37]{};
    be<f32> mField6c{};
    be<f32> mField70{};
    be<f32> mField74{};
    be<f32> mWaitTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InsectRoam, mTerritoryRadius_s, 0x20);
        BOTW_CHECK_OFFSET(InsectRoam, mTerritoryRadiusRnd_s, 0x24);
        BOTW_CHECK_OFFSET(InsectRoam, mMoveDist_s, 0x28);
        BOTW_CHECK_OFFSET(InsectRoam, mWaitTime_s, 0x2c);
        BOTW_CHECK_OFFSET(InsectRoam, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(InsectRoam, mFlag34, 0x34);
        BOTW_CHECK_OFFSET(InsectRoam, mField6c, 0x6c);
        BOTW_CHECK_OFFSET(InsectRoam, mField70, 0x70);
        BOTW_CHECK_OFFSET(InsectRoam, mField74, 0x74);
        BOTW_CHECK_OFFSET(InsectRoam, mWaitTimer, 0x78);
    }
};
BOTW_CHECK_SIZE(InsectRoam, 0x7c);

} // namespace uking::ai
