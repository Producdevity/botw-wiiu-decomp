// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDummyTriggerAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DummyTriggerAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd14u, 0x104925e4u, 0x10281b64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10281b54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10281b44u>>(type);
}

BOTW_EXPORT(0x031147dc, &constructAction<DummyTriggerAction, 0x10281b74u>);
BOTW_EXPORT(0x03114840, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0311494c, &DummyTriggerAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
