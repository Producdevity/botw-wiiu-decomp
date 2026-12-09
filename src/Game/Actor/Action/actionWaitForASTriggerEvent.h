// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaitForASTriggerEvent : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mEventType_d{};
    sead::SafeString mActorName_d{};
    sead::SafeString mUniqueName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaitForASTriggerEvent, mEventType_d, 0x10);
        BOTW_CHECK_OFFSET(WaitForASTriggerEvent, mActorName_d, 0x14);
        BOTW_CHECK_OFFSET(WaitForASTriggerEvent, mUniqueName_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(WaitForASTriggerEvent, 0x24);

} // namespace uking::action
