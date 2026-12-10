// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DropWeapon : public ksys::act::ai::Action {
  public:
    void calc_();
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mWeaponDropSpeedXZ_s{};
    gptr<const be<f32>> mWeaponDropSpeedY_s{};
    gptr<const be<f32>> mAngleOffsetY_s{};
    gptr<const be<bool>> mChemReset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DropWeapon, mWeaponIdx_s, 0x24);
        BOTW_CHECK_OFFSET(DropWeapon, mWeaponDropSpeedXZ_s, 0x28);
        BOTW_CHECK_OFFSET(DropWeapon, mWeaponDropSpeedY_s, 0x2c);
        BOTW_CHECK_OFFSET(DropWeapon, mAngleOffsetY_s, 0x30);
        BOTW_CHECK_OFFSET(DropWeapon, mChemReset_s, 0x34);
    }
};
BOTW_CHECK_SIZE(DropWeapon, 0x38);

} // namespace uking::action
