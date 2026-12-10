// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DieAnmDropWeapon : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x10);
    gptr<const be<f32>> mWeaponDropSpeedY_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DieAnmDropWeapon, mWeaponDropSpeedY_s, 0x20); }
};
BOTW_CHECK_SIZE(DieAnmDropWeapon, 0x24);

} // namespace uking::action
