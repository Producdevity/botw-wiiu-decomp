// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GiantNavMoveTarget : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mReachTargetArea_s{};
    gptr<const be<f32>> mRepathTime_s{};
    gptr<const be<f32>> mTooFarDist_s{};
    gptr<const be<f32>> mTargetVMax_s{};
    gptr<const be<f32>> mTargetVMin_s{};
    gptr<const be<f32>> mFrontAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<void> mNavCtrl{};
    u8 mStatePad1[0xc]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantNavMoveTarget, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(GiantNavMoveTarget, mReachTargetArea_s, 0x24);
        BOTW_CHECK_OFFSET(GiantNavMoveTarget, mRepathTime_s, 0x28);
        BOTW_CHECK_OFFSET(GiantNavMoveTarget, mTooFarDist_s, 0x2c);
        BOTW_CHECK_OFFSET(GiantNavMoveTarget, mTargetVMax_s, 0x30);
        BOTW_CHECK_OFFSET(GiantNavMoveTarget, mTargetVMin_s, 0x34);
        BOTW_CHECK_OFFSET(GiantNavMoveTarget, mFrontAngle_s, 0x38);
        BOTW_CHECK_OFFSET(GiantNavMoveTarget, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(GiantNavMoveTarget, mNavCtrl, 0x40);
    }
};
BOTW_CHECK_SIZE(GiantNavMoveTarget, 0x50);

} // namespace uking::ai
