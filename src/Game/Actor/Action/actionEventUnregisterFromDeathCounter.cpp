// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventUnregisterFromDeathCounter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventUnregisterFromDeathCounter::loadParams_() { getDynamicParam(&mActorName_d, "ActorName"); }

bool EventUnregisterFromDeathCounter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885a8u, 0x104885acu, 0x10043f68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10043f58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10043f48u>>(type);
}

bool EventUnregisterFromDeathCounter::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046d6c0u);
    botw::abi::call<void>(0x032bc22cu, gval_1, &mActorName_d);
    return true;
}

BOTW_EXPORT(0x021c5acc, &EventUnregisterFromDeathCounter::oneShot_);
BOTW_EXPORT(0x021c5a78, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c5b04, &EventUnregisterFromDeathCounter::loadParams_);
BOTW_EXPORT(0x021c5ec8, &EventUnregisterFromDeathCounter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
