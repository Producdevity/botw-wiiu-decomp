// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalRndMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mSearchNextPathRadius_s{};
    gptr<const be<f32>> mRadiusLimit_s{};
    gptr<const be<f32>> mForwardDirDistCoefficient_s{};
    gptr<const be<f32>> mDirRandomMinRatio_s{};
    gptr<const be<f32>> mDirRangeAngle_s{};
    gptr<const be<f32>> mRejectDistRatio_s{};
    gptr<const be<f32>> mContinueAddSearchAngle_s{};
    gptr<const be<f32>> mContinueReduceDistRatio_s{};
    gptr<const be<f32>> mContinueReduceRejectDistRatio_s{};
    gptr<const be<f32>> mTerritoryArea_m{};
    gptr<const be<bool>> mEnableNoEntryAreaCheck_m{};
    gptr<be<f32>> mFramesStuckOnTerrain_a{};
    gptr<be<bool>> mIsStuckOnTerrain_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalRndMove, mSearchNextPathRadius_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalRndMove, mRadiusLimit_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalRndMove, mForwardDirDistCoefficient_s, 0x28);
        BOTW_CHECK_OFFSET(AnimalRndMove, mDirRandomMinRatio_s, 0x2c);
        BOTW_CHECK_OFFSET(AnimalRndMove, mDirRangeAngle_s, 0x30);
        BOTW_CHECK_OFFSET(AnimalRndMove, mRejectDistRatio_s, 0x34);
        BOTW_CHECK_OFFSET(AnimalRndMove, mContinueAddSearchAngle_s, 0x38);
        BOTW_CHECK_OFFSET(AnimalRndMove, mContinueReduceDistRatio_s, 0x3c);
        BOTW_CHECK_OFFSET(AnimalRndMove, mContinueReduceRejectDistRatio_s, 0x40);
        BOTW_CHECK_OFFSET(AnimalRndMove, mTerritoryArea_m, 0x44);
        BOTW_CHECK_OFFSET(AnimalRndMove, mEnableNoEntryAreaCheck_m, 0x48);
        BOTW_CHECK_OFFSET(AnimalRndMove, mFramesStuckOnTerrain_a, 0x4c);
        BOTW_CHECK_OFFSET(AnimalRndMove, mIsStuckOnTerrain_a, 0x50);
    }
};
BOTW_CHECK_SIZE(AnimalRndMove, 0x54);

} // namespace uking::ai
