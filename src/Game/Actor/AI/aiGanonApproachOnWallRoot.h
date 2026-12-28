// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonApproachOnWallRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mApproachTime_s{};
    gptr<const be<f32>> mMinDist_s{};
    gptr<const be<f32>> mMaxDist_s{};
    gptr<const be<f32>> mFinDist_s{};
    gptr<const be<bool>> mIsInterpolateYUp_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<u32> mField38{};
    sead::Vector3f mDir3c{};
    be<f32> mTimer48{};
    be<f32> mField4c{};
    be<f32> mField50{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mApproachTime_s, 0x20);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mMinDist_s, 0x24);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mMaxDist_s, 0x28);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mFinDist_s, 0x2c);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mIsInterpolateYUp_s, 0x30);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mField38, 0x38);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mDir3c, 0x3c);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mTimer48, 0x48);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mField4c, 0x4c);
        BOTW_CHECK_OFFSET(GanonApproachOnWallRoot, mField50, 0x50);
    }
};
BOTW_CHECK_SIZE(GanonApproachOnWallRoot, 0x54);

} // namespace uking::ai
