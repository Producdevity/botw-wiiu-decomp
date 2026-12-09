// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventIncreaseRupeeAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventIncreaseRupeeAction::loadParams_() { getDynamicParam(&mValue_d, "Value"); }

bool EventIncreaseRupeeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd7cu, 0x10492c84u, 0x102a5540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5520u>>(type);
}

BOTW_EXPORT(0x032b4cac, &constructAction<EventIncreaseRupeeAction, 0x102a5568u>);
BOTW_EXPORT(0x032b4dbc, &EventIncreaseRupeeAction::loadParams_);
BOTW_EXPORT(0x032b51a4, &EventIncreaseRupeeAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b5260, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
