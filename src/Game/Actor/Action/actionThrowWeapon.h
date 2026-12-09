// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ThrowWeapon : public ksys::act::ai::Action {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mSpeedMin_s{};
    gptr<const be<f32>> mSpeedMax_s{};
    gptr<const be<f32>> mThrowAng_s{};
    gptr<const be<f32>> mThrowBoomerangAng_s{};
    gptr<const be<f32>> mThrowBoomerangSpeedMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<bool>> mIsForceDead_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ThrowWeapon, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(ThrowWeapon, mSpeedMin_s, 0x1c);
        BOTW_CHECK_OFFSET(ThrowWeapon, mSpeedMax_s, 0x20);
        BOTW_CHECK_OFFSET(ThrowWeapon, mThrowAng_s, 0x24);
        BOTW_CHECK_OFFSET(ThrowWeapon, mThrowBoomerangAng_s, 0x28);
        BOTW_CHECK_OFFSET(ThrowWeapon, mThrowBoomerangSpeedMax_s, 0x2c);
        BOTW_CHECK_OFFSET(ThrowWeapon, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(ThrowWeapon, mIsForceDead_s, 0x34);
    }
};
BOTW_CHECK_SIZE(ThrowWeapon, 0x38);

} // namespace uking::action
