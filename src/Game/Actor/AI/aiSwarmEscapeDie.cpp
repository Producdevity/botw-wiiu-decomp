// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwarmEscapeDie.h"

namespace uking::ai {

bool SwarmEscapeDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd40u, 0x1048dd3cu, 0x10161888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10161878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10161868u>>(type);
}

bool SwarmEscapeDie::init_(sead::Heap* heap) { return true; }

void SwarmEscapeDie::leave_() {}

void SwarmEscapeDie::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mRiseHeight_s, "RiseHeight");
    getStaticParam(&mRiseDist_s, "RiseDist");
    getStaticParam(&mEndDist_s, "EndDist");
}

BOTW_EXPORT(0x0290c5ec, &SwarmEscapeDie::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0290bafc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0290bb50, &SwarmEscapeDie::init_);
BOTW_EXPORT(0x0290c340, &SwarmEscapeDie::leave_);
BOTW_EXPORT(0x0290c344, &SwarmEscapeDie::loadParams_);

} // namespace uking::ai
