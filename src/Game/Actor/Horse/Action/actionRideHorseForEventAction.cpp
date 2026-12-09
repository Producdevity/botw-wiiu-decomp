// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionRideHorseForEventAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RideHorseForEventAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900e4u, 0x10492d1cu, 0x102a9bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a9becu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a9bdcu>>(type);
}

BOTW_EXPORT(0x032d62d4, &constructAction<RideHorseForEventAction, 0x102a9c24u>);
BOTW_EXPORT(0x032d6338, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d6670, &RideHorseForEventAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
