// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ArrowChargeAndShoot : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void loadParams_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x1c);
    gptr<const be<s32>> mWeaponIdx_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ArrowChargeAndShoot, mWeaponIdx_s, 0x2c); }
};
BOTW_CHECK_SIZE(ArrowChargeAndShoot, 0x30);

} // namespace uking::action
