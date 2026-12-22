// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventResetQuestAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EventResetQuestAction::oneShot_() {
    void* quest_mgr = detail::readGlobalPtr(0x1046ff38u);
    if (!quest_mgr)
        return false;
    botw::abi::call<void>(0x034e1a2cu, quest_mgr, &mQuestName_d);
    return true;
}

void EventResetQuestAction::loadParams_() { getDynamicParam(&mQuestName_d, "QuestName"); }

bool EventResetQuestAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd94u, 0x10492ca0u, 0x102a6164u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6144u>>(type);
}

BOTW_EXPORT(0x032b89a8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b89fc, &EventResetQuestAction::oneShot_);
BOTW_EXPORT(0x032b8a54, &EventResetQuestAction::loadParams_);
BOTW_EXPORT(0x032b8e58, &EventResetQuestAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
