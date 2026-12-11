// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ShootArrow : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mStopSpeedRatio_s{};
    gptr<const be<f32>> mStopRotSpeedRatio_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mOffsetRangeMin_s{};
    gptr<const be<f32>> mOffsetRangeMax_s{};
    gptr<const be<f32>> mOffsetRateByDist_s{};
    gptr<const be<f32>> mOffsetRangeMinOutOfScreen_s{};
    gptr<const be<f32>> mOffsetRangeMaxOutOfScreen_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShootArrow, mStopSpeedRatio_s, 0x10);
        BOTW_CHECK_OFFSET(ShootArrow, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(ShootArrow, mASName_s, 0x30);
        BOTW_CHECK_OFFSET(ShootArrow, mTargetPos_d, 0x38);
    }
};
BOTW_CHECK_SIZE(ShootArrow, 0x3c);

} // namespace uking::action
