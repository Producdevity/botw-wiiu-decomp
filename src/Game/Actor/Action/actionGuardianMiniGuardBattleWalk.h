// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniGuardBattleWalk : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x68);
    gptr<const be<s32>> mASSlot_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniGuardBattleWalk, mASSlot_s, 0x78);
        BOTW_CHECK_OFFSET(GuardianMiniGuardBattleWalk, mASName_s, 0x7c);
    }
};
BOTW_CHECK_SIZE(GuardianMiniGuardBattleWalk, 0x84);

} // namespace uking::action
