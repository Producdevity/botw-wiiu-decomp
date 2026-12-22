// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventRollbackQuestAction : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mQuestName_d{};
    sead::SafeString mStepName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventRollbackQuestAction, mQuestName_d, 0x10);
        BOTW_CHECK_OFFSET(EventRollbackQuestAction, mStepName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(EventRollbackQuestAction, 0x20);

} // namespace uking::action
