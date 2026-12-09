// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventCloseMessageTipsAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventCloseMessageTipsAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd60u, 0x10492c68u, 0x102a4a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a4a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a4a00u>>(type);
}

BOTW_EXPORT(0x032b1518, &constructAction<EventCloseMessageTipsAction, 0x102a4a30u>);
BOTW_EXPORT(0x032b157c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b16ec, &EventCloseMessageTipsAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
