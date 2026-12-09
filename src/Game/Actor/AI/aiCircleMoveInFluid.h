// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CircleMoveInFluid : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRadiusX_s{};
    gptr<const be<f32>> mRadiusZ_s{};
    gptr<const be<f32>> mMinRandRadiusRate_s{};
    gptr<const be<f32>> mMaxRandRadiusRate_s{};
    gptr<const be<f32>> mAddAngleRateX_s{};
    gptr<const be<f32>> mAddAngleRateZ_s{};
    gptr<const be<f32>> mRandRangeY_s{};
    gptr<const be<f32>> mRandRangeYOffest_s{};
    gptr<const be<f32>> mLimitSpeedMoveY_s{};
    gptr<const be<f32>> mChangeInterval_s{};
    gptr<const be<f32>> mRandChangeInterval_s{};
    gptr<const be<f32>> mReverseMoveRate_s{};
    gptr<const be<bool>> mIsSetSystemDeleteDistance_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mRadiusX_s, 0x24);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mRadiusZ_s, 0x28);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mMinRandRadiusRate_s, 0x2c);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mMaxRandRadiusRate_s, 0x30);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mAddAngleRateX_s, 0x34);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mAddAngleRateZ_s, 0x38);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mRandRangeY_s, 0x3c);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mRandRangeYOffest_s, 0x40);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mLimitSpeedMoveY_s, 0x44);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mChangeInterval_s, 0x48);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mRandChangeInterval_s, 0x4c);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mReverseMoveRate_s, 0x50);
        BOTW_CHECK_OFFSET(CircleMoveInFluid, mIsSetSystemDeleteDistance_s, 0x54);
    }
};
BOTW_CHECK_SIZE(CircleMoveInFluid, 0x58);

} // namespace uking::ai
