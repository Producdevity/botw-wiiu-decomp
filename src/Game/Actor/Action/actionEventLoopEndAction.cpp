// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventLoopEndAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventLoopEndAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd84u, 0x10492c8cu, 0x102a57b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a57a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5798u>>(type);
}

BOTW_EXPORT(0x032b54e0, &constructAction<EventLoopEndAction, 0x102a57d0u>);
BOTW_EXPORT(0x032b5544, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b5690, &EventLoopEndAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
