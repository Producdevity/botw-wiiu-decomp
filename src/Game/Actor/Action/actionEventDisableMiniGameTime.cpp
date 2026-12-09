// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDisableMiniGameTime.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventDisableMiniGameTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488340u, 0x10488344u, 0x1003d698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d678u>>(type);
}

BOTW_EXPORT(0x021a20b4, &constructAction<EventDisableMiniGameTime, 0x1003d6bcu>);
BOTW_EXPORT(0x021a2118, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a2480, &EventDisableMiniGameTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
