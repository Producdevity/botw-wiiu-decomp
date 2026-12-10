// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniGuardTurn : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x50);
    gptr<const be<s32>> mASSlot_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniGuardTurn, mASSlot_s, 0x60);
        BOTW_CHECK_OFFSET(GuardianMiniGuardTurn, mASName_s, 0x64);
    }
};
BOTW_CHECK_SIZE(GuardianMiniGuardTurn, 0x6c);

} // namespace uking::action
