// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardWithAS : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x5c);
    gptr<const be<s32>> mASSlot_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardWithAS, mASSlot_s, 0x6c);
        BOTW_CHECK_OFFSET(GuardWithAS, mASName_s, 0x70);
    }
};
BOTW_CHECK_SIZE(GuardWithAS, 0x78);

} // namespace uking::action
