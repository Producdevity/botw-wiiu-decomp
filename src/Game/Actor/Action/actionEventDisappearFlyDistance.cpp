// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDisappearFlyDistance.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventDisappearFlyDistance::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488358u, 0x1048835cu, 0x1003d920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d900u>>(type);
}

bool EventDisappearFlyDistance::oneShot_() {
    botw::abi::call<void>(0x030776b4u, this);
    return true;
}

BOTW_EXPORT(0x021a2a50, &EventDisappearFlyDistance::oneShot_);
BOTW_EXPORT(0x021a2998, &constructAction<EventDisappearFlyDistance, 0x1003d944u>);
BOTW_EXPORT(0x021a29fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a2d38, &EventDisappearFlyDistance::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
