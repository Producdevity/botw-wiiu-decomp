// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkFollowWait.h"

namespace uking::ai {

bool WolfLinkFollowWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e34cu, 0x1048e348u, 0x10175920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10175910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10175900u>>(type);
}

void WolfLinkFollowWait::leave_() {}

void WolfLinkFollowWait::loadParams_() {
    getStaticParam(&mTurnThreshold_s, "TurnThreshold");
    getStaticParam(&mLockonTurnThreshold_s, "LockonTurnThreshold");
}

BOTW_EXPORT(0x0299358c, &WolfLinkFollowWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02992b88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0299314c, &WolfLinkFollowWait::leave_);
BOTW_EXPORT(0x02993150, &WolfLinkFollowWait::loadParams_);

} // namespace uking::ai
