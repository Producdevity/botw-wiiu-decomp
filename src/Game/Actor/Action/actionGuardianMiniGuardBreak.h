// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniGuardBreak : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x24]{};
    gptr<const be<s32>> mASSlot_s{};
    sead::SafeString mGuardBreakASName_s{};
    sead::SafeString mOtherASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniGuardBreak, mASSlot_s, 0x34);
        BOTW_CHECK_OFFSET(GuardianMiniGuardBreak, mGuardBreakASName_s, 0x38);
        BOTW_CHECK_OFFSET(GuardianMiniGuardBreak, mOtherASName_s, 0x40);
    }
};
BOTW_CHECK_SIZE(GuardianMiniGuardBreak, 0x48);

} // namespace uking::action
