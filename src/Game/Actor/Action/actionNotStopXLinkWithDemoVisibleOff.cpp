// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNotStopXLinkWithDemoVisibleOff.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NotStopXLinkWithDemoVisibleOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870c0u, 0x104870c4u, 0x10010424u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010404u>>(type);
}

BOTW_EXPORT(0x02087c5c, &constructAction<NotStopXLinkWithDemoVisibleOff, 0x10010634u>);
BOTW_EXPORT(0x02087cc0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02088614, &NotStopXLinkWithDemoVisibleOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
