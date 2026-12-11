// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FlyInsectRoam : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mTerritoryRadius_s{};
    gptr<const be<f32>> mTerritoryRadiusRand_s{};
    gptr<const be<f32>> mMinHeight_s{};
    gptr<const be<f32>> mMaxHeight_s{};
    gptr<const be<f32>> mRePathDist_s{};
    gptr<const be<f32>> mRePathDistRand_s{};
    gptr<const be<f32>> mRePathYDistRand_s{};
    gptr<const be<f32>> mMaxRotRand_s{};
    gptr<const be<f32>> mMaxRotRandOuter_s{};
    gptr<const be<bool>> mIsEnableOnLand_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x4c, 0xc);
    be<f32> mTerritoryRadius{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyInsectRoam, mTerritoryRadius_s, 0x20);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mTerritoryRadiusRand_s, 0x24);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mMinHeight_s, 0x28);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mMaxHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mRePathDist_s, 0x30);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mRePathDistRand_s, 0x34);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mRePathYDistRand_s, 0x38);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mMaxRotRand_s, 0x3c);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mMaxRotRandOuter_s, 0x40);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mIsEnableOnLand_s, 0x44);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mTargetPos_d, 0x48);
        BOTW_CHECK_OFFSET(FlyInsectRoam, mTerritoryRadius, 0x58);
    }
};
BOTW_CHECK_SIZE(FlyInsectRoam, 0x5c);

} // namespace uking::ai
