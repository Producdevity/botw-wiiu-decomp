// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRideShoot : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mOffsetRangeMin_s{};
    gptr<const be<f32>> mOffsetRangeMax_s{};
    gptr<const be<f32>> mOffsetRateByDist_s{};
    gptr<const be<f32>> mOffsetRangeMinOutOfScreen_s{};
    gptr<const be<f32>> mOffsetRangeMaxOutOfScreen_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideShoot, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(HorseRideShoot, mOffsetRangeMin_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseRideShoot, mOffsetRangeMax_s, 0x20);
        BOTW_CHECK_OFFSET(HorseRideShoot, mOffsetRateByDist_s, 0x24);
        BOTW_CHECK_OFFSET(HorseRideShoot, mOffsetRangeMinOutOfScreen_s, 0x28);
        BOTW_CHECK_OFFSET(HorseRideShoot, mOffsetRangeMaxOutOfScreen_s, 0x2c);
        BOTW_CHECK_OFFSET(HorseRideShoot, mASName_s, 0x30);
        BOTW_CHECK_OFFSET(HorseRideShoot, mTargetPos_d, 0x38);
    }
};
BOTW_CHECK_SIZE(HorseRideShoot, 0x3c);

} // namespace uking::action
