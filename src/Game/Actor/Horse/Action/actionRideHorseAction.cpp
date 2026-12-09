// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionRideHorseAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void RideHorseAction::loadParams_() { getDynamicParam(&mHorse_d, "Horse"); }

bool RideHorseAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900e0u, 0x10492d18u, 0x102a9abcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a9aacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a9a9cu>>(type);
}

BOTW_EXPORT(0x032d5cd8, &constructAction<RideHorseAction, 0x102a9adcu>);
BOTW_EXPORT(0x032d5d44, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d5df4, &RideHorseAction::loadParams_);
BOTW_EXPORT(0x032d6218, &RideHorseAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
