// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwarmStopTimerEscape.h"

namespace uking::ai {

bool SwarmStopTimerEscape::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd54u, 0x1048dd58u, 0x101620c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dd40u, 0x1048dd3cu, 0x101620b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101620a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10162098u>>(type);
}

bool SwarmStopTimerEscape::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0290bb50u, this, heap);
}

void SwarmStopTimerEscape::loadParams_() {
    botw::abi::call<void>(0x0290c344u, this); // uking::ai::SwarmEscapeDie::loadParams_
    getStaticParam(&mStopActorName_s, "StopActorName");
}

BOTW_EXPORT(0x0290f128, &SwarmStopTimerEscape::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0290e990, &SwarmStopTimerEscape::init_);
BOTW_EXPORT(0x0290ee18, &SwarmStopTimerEscape::loadParams_);

} // namespace uking::ai
