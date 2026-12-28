// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class LynelNavMoveNoStop : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mReachTargetArea_s{};
    gptr<const be<f32>> mRepathTime_s{};
    gptr<const be<f32>> mTooFarDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x34, 0xc);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelNavMoveNoStop, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(LynelNavMoveNoStop, mReachTargetArea_s, 0x24);
        BOTW_CHECK_OFFSET(LynelNavMoveNoStop, mRepathTime_s, 0x28);
        BOTW_CHECK_OFFSET(LynelNavMoveNoStop, mTooFarDist_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelNavMoveNoStop, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(LynelNavMoveNoStop, 0x40);

} // namespace uking::ai
