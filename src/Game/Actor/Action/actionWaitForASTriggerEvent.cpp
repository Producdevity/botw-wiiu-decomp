// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitForASTriggerEvent.h"

namespace uking::action {

void WaitForASTriggerEvent::loadParams_() {
    getDynamicParam(&mEventType_d, "EventType");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

bool WaitForASTriggerEvent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae04u, 0x1048ae08u, 0x100b7308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b72f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b72e8u>>(type);
}

BOTW_EXPORT(0x02447234, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244750c, &WaitForASTriggerEvent::loadParams_);
BOTW_EXPORT(0x02448678, &WaitForASTriggerEvent::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
