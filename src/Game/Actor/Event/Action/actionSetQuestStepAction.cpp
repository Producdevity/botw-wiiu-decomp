// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Event/Action/actionSetQuestStepAction.h"

namespace uking::action {

void SetQuestStepAction::loadParams_() {
    getDynamicParam(&mForceRunTelop_d, "ForceRunTelop");
    getDynamicParam(&mQuestName_d, "QuestName");
    getDynamicParam(&mStepName_d, "StepName");
}

BOTW_EXPORT(0x032bb1ec, &SetQuestStepAction::loadParams_);

} // namespace uking::action
