// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkToggleWeaponXLinkSleep : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mToggle_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkToggleWeaponXLinkSleep, mToggle_s, 0x10); }
};
BOTW_CHECK_SIZE(ForkToggleWeaponXLinkSleep, 0x14);

} // namespace uking::action
