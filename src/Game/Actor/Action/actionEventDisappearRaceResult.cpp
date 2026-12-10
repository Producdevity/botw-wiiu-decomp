// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDisappearRaceResult.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventDisappearRaceResult::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488368u, 0x1048836cu, 0x1003dba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003db98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003db88u>>(type);
}

bool EventDisappearRaceResult::oneShot_() {
    botw::abi::call<void>(0x03077818u, this);
    return true;
}

BOTW_EXPORT(0x021a3308, &EventDisappearRaceResult::oneShot_);
BOTW_EXPORT(0x021a3250, &constructAction<EventDisappearRaceResult, 0x1003dbccu>);
BOTW_EXPORT(0x021a32b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a35f0, &EventDisappearRaceResult::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
