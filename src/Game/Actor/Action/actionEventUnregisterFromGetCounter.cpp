// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventUnregisterFromGetCounter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventUnregisterFromGetCounter::loadParams_() { getDynamicParam(&mActorName_d, "ActorName"); }

bool EventUnregisterFromGetCounter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885b0u, 0x104885b4u, 0x100440a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10044094u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10044084u>>(type);
}

bool EventUnregisterFromGetCounter::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046d6c0u);
    botw::abi::call<void>(0x032bc614u, gval_1, &mActorName_d);
    return true;
}

BOTW_EXPORT(0x021c606c, &EventUnregisterFromGetCounter::oneShot_);
BOTW_EXPORT(0x021c6018, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c60a4, &EventUnregisterFromGetCounter::loadParams_);
BOTW_EXPORT(0x021c6468, &EventUnregisterFromGetCounter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
