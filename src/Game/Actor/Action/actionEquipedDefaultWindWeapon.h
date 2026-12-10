// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EquipedDefaultWindWeapon : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<f32>> mWindRadius_s{};
    gptr<const be<f32>> mWindRadiusLarge_s{};
    gptr<const be<f32>> mWindSpeed_s{};
    gptr<const be<f32>> mWindSpeedLarge_s{};
    gptr<const be<f32>> mWindSpeedRate1_s{};
    gptr<const be<f32>> mWindSpeedRate2_s{};
    gptr<const be<f32>> mWindSpeedRate3_s{};
    gptr<const be<f32>> mWindLength_s{};
    gptr<const be<f32>> mCapsuleMaxSpeed_s{};
    gptr<const be<f32>> mWindReduceRate_s{};
    gptr<const be<f32>> mWindReduceRateLarge_s{};
    gptr<const be<f32>> mWindFlyingDist_s{};
    gptr<const be<f32>> mWindFlyingDistLarge_s{};
    gptr<const be<f32>> mWindFlyingDistRate1_s{};
    gptr<const be<f32>> mWindFlyingDistRate2_s{};
    gptr<const be<f32>> mWindFlyingDistRate3_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindRadius_s, 0x24);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindRadiusLarge_s, 0x28);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindSpeedLarge_s, 0x30);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindSpeedRate1_s, 0x34);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindSpeedRate2_s, 0x38);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindSpeedRate3_s, 0x3c);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindLength_s, 0x40);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mCapsuleMaxSpeed_s, 0x44);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindReduceRate_s, 0x48);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindReduceRateLarge_s, 0x4c);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindFlyingDist_s, 0x50);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindFlyingDistLarge_s, 0x54);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindFlyingDistRate1_s, 0x58);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindFlyingDistRate2_s, 0x5c);
        BOTW_CHECK_OFFSET(EquipedDefaultWindWeapon, mWindFlyingDistRate3_s, 0x60);
    }
};
BOTW_CHECK_SIZE(EquipedDefaultWindWeapon, 0x64);

} // namespace uking::action
