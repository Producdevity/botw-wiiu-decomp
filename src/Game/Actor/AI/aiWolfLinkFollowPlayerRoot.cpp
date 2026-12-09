// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkFollowPlayerRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WolfLinkFollowPlayerRoot::loadParams_() {
    botw::abi::call<void>(0x026b40f0u, this); // uking::ai::HorseFollow::loadParams_
    getStaticParam(&mLateralDistance_s, "LateralDistance");
    getStaticParam(&mAnteriorDistanceStop_s, "AnteriorDistanceStop");
    getStaticParam(&mAnteriorDistanceRun_s, "AnteriorDistanceRun");
    getStaticParam(&mAnteriorDistanceSprint_s, "AnteriorDistanceSprint");
}

bool WolfLinkFollowPlayerRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e344u, 0x1048e340u, 0x10175678u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2b4u, 0x1048b2b8u, 0x10175668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10175658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10175648u>>(type);
}

BOTW_EXPORT(0x02991a38, &WolfLinkFollowPlayerRoot::loadParams_);

BOTW_EXPORT(0x02990eb8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026b3778u>);
BOTW_EXPORT(0x02992988, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029929e8, &WolfLinkFollowPlayerRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
