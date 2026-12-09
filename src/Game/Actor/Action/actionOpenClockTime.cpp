// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenClockTime.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OpenClockTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fb4u, 0x10489fb8u, 0x1008b30cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b2fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b2ecu>>(type);
}

BOTW_EXPORT(0x023464b4, &constructAction<OpenClockTime, 0x1008b330u>);
BOTW_EXPORT(0x02346518, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023468ac, &OpenClockTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
