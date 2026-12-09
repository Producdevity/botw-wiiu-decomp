// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkOnEnterWeaponUse : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkOnEnterWeaponUse, mWeaponIdx_s, 0x10); }
};
BOTW_CHECK_SIZE(ForkOnEnterWeaponUse, 0x14);

} // namespace uking::action
