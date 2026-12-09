// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonApproachOnWallRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mApproachTime_s{};
    gptr<const be<f32>> mMinDist_s{};
    gptr<const be<f32>> mMaxDist_s{};
    gptr<const be<f32>> mFinDist_s{};
    gptr<const be<bool>> mIsInterpolateYUp_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mApproachTime_s, 0x20);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mMinDist_s, 0x24);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mMaxDist_s, 0x28);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mFinDist_s, 0x2c);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mIsInterpolateYUp_s, 0x30);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(GanonApproachOnWallRoot, 0x38);

} // namespace uking::ai
