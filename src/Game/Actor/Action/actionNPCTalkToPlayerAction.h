// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTalkToPlayerAction : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mMessageId_d{};
    sead::SafeString mASKeyName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTalkToPlayerAction, mMessageId_d, 0x10);
        BOTW_CHECK_OFFSET(NPCTalkToPlayerAction, mASKeyName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(NPCTalkToPlayerAction, 0x20);

} // namespace uking::action
