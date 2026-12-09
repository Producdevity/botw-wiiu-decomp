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

bool WolfLinkShiekSensorRoot::init_(sead::Heap* heap) { return true; }

void WolfLinkShiekSensorRoot::leave_() {}

BOTW_EXPORT(0x029a07dc, &WolfLinkShiekSensorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029a00a4, &WolfLinkShiekSensorRoot::loadParams_);

BOTW_EXPORT(0x0299fd38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0299fd8c, &WolfLinkShiekSensorRoot::init_);
BOTW_EXPORT(0x029a00a0, &WolfLinkShiekSensorRoot::leave_);

} // namespace uking::ai
