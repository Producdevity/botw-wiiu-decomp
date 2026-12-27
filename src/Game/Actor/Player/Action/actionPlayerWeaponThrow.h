// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerWeaponThrow : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mThrowSpeedY_s{};
    gptr<const be<f32>> mThrowSpeedF_s{};
    gptr<const be<f32>> mSquatThrowSpeedF_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerWeaponThrow, mThrowSpeedY_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerWeaponThrow, mThrowSpeedF_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerWeaponThrow, mSquatThrowSpeedF_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerWeaponThrow, 0x20);

} // namespace uking::action
