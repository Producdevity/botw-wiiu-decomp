// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDummyAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventDummyAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd64u, 0x10492c6cu, 0x102a4b50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a4b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a4b30u>>(type);
}

BOTW_EXPORT(0x032b17a8, &constructAction<EventDummyAction, 0x102a4b60u>);
BOTW_EXPORT(0x032b180c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b1918, &EventDummyAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
