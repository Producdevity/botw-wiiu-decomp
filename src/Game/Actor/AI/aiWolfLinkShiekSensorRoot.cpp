// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkShiekSensorRoot.h"

namespace uking::ai {

bool WolfLinkShiekSensorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e39cu, 0x1048e398u, 0x10176f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10176f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10176f24u>>(type);
}

void WolfLinkShiekSensorRoot::loadParams_() {
    if (getStaticParam(&mDistanceUntilUpdateTarget_s, "DistanceUntilUpdateTarget")) {
        const f32 dist = *mDistanceUntilUpdateTarget_s;
        mDistanceUntilUpdateTargetSq = dist * dist;
    }
    getDynamicParam(&mUpdateTarget_d, "UpdateTarget");
}

BOTW_EXPORT(0x029a07dc, &WolfLinkShiekSensorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029a00a4, &WolfLinkShiekSensorRoot::loadParams_);

} // namespace uking::ai
