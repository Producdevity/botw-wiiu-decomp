// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTriggerAllPartsSleep.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool TriggerAllPartsSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad2cu, 0x1048ad30u, 0x100b3a1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3a0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b39fcu>>(type);
}

BOTW_EXPORT(0x0242f748, &constructAction<TriggerAllPartsSleep, 0x100b3a80u>);
BOTW_EXPORT(0x0242f7ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0242fc64, &TriggerAllPartsSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
