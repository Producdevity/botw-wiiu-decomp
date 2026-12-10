// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRideAttack : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x18);
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mJustAvoidSideDist_s{};
    gptr<const be<f32>> mJustAvoidBackDist_s{};
    gptr<const be<f32>> mJustAvoidAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideAttack, mWeaponIdx_s, 0x28);
        BOTW_CHECK_OFFSET(HorseRideAttack, mJustAvoidSideDist_s, 0x2c);
        BOTW_CHECK_OFFSET(HorseRideAttack, mJustAvoidBackDist_s, 0x30);
        BOTW_CHECK_OFFSET(HorseRideAttack, mJustAvoidAngle_s, 0x34);
    }
};
BOTW_CHECK_SIZE(HorseRideAttack, 0x38);

} // namespace uking::action
