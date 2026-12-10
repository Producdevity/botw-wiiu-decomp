// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniGuardSideWalk : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4c);
    gptr<const be<s32>> mASSlot_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniGuardSideWalk, mASSlot_s, 0x5c);
        BOTW_CHECK_OFFSET(GuardianMiniGuardSideWalk, mASName_s, 0x60);
    }
};
BOTW_CHECK_SIZE(GuardianMiniGuardSideWalk, 0x68);

} // namespace uking::action
