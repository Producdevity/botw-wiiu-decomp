// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Event/Action/actionSetQuestStepAction.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SetQuestStepAction::loadParams_() {
    getDynamicParam(&mForceRunTelop_d, "ForceRunTelop");
    getDynamicParam(&mQuestName_d, "QuestName");
    getDynamicParam(&mStepName_d, "StepName");
}

bool SetQuestStepAction::oneShot_() {
    constexpr u32 kQuestMgr = 0x1046ff38u;
    constexpr u32 kSetQuestStep = 0x034e3484u;
    if (auto* quest_mgr = detail::readGlobalPtr(kQuestMgr)) {
        botw::abi::call<void>(kSetQuestStep, quest_mgr, &mQuestName_d, &mStepName_d,
                              detail::readField<u8>(detail::ptrOf(mForceRunTelop_d), 0), 0);
    }
    return true;
}

BOTW_EXPORT(0x032bb1ec, &SetQuestStepAction::loadParams_);
BOTW_EXPORT(0x032bb198, &SetQuestStepAction::oneShot_);

} // namespace uking::action
