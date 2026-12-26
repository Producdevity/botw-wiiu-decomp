// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetQuestStepAction : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();

  protected:
    gptr<be<bool>> mForceRunTelop_d{};
    sead::SafeString mQuestName_d{};
    sead::SafeString mStepName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetQuestStepAction, mForceRunTelop_d, 0x10);
        BOTW_CHECK_OFFSET(SetQuestStepAction, mQuestName_d, 0x14);
        BOTW_CHECK_OFFSET(SetQuestStepAction, mStepName_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(SetQuestStepAction, 0x24);

} // namespace uking::action
