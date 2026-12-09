// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventRollbackQuestAction.h"

namespace uking::action {

void EventRollbackQuestAction::loadParams_() {
    getDynamicParam(&mQuestName_d, "QuestName");
    getDynamicParam(&mStepName_d, "StepName");
}

bool EventRollbackQuestAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd98u, 0x10492ca4u, 0x102a62a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6288u>>(type);
}

BOTW_EXPORT(0x032b8fd8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b90a4, &EventRollbackQuestAction::loadParams_);
BOTW_EXPORT(0x032b95dc, &EventRollbackQuestAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
