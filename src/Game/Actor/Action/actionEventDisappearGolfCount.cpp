// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDisappearGolfCount.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventDisappearGolfCount::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488360u, 0x10488364u, 0x1003da64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003da54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003da44u>>(type);
}

bool EventDisappearGolfCount::oneShot_() {
    botw::abi::call<void>(0x030774f8u, this);
    return true;
}

BOTW_EXPORT(0x021a2eac, &EventDisappearGolfCount::oneShot_);
BOTW_EXPORT(0x021a2df4, &constructAction<EventDisappearGolfCount, 0x1003da88u>);
BOTW_EXPORT(0x021a2e58, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a3194, &EventDisappearGolfCount::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
