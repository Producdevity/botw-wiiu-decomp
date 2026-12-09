// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkRagdollOff.h"

namespace uking::action {

bool ForkRagdollOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d40u, 0x10488d44u, 0x10058338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10058318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10058308u>>(type);
}

void ForkRagdollOff::loadParams_() {
    getStaticParam(&mOffTiming_s, "OffTiming");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

void ForkRagdollOff::calc_() {}

BOTW_EXPORT(0x0221b664, &ForkRagdollOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0221b388, &ForkRagdollOff::loadParams_);

BOTW_EXPORT(0x0221b260, &ForkRagdollOff::calc_);

} // namespace uking::action
