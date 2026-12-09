// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiZokuchoSunazarashi.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ZokuchoSunazarashi::loadParams_() {
    getStaticParam(&mPlayerLostDis_s, "PlayerLostDis");
    getStaticParam(&mLeadPlayerAngle_s, "LeadPlayerAngle");
    getStaticParam(&mMoveTargetDist_s, "MoveTargetDist");
    getStaticParam(&mStopMoveDist_s, "StopMoveDist");
    getStaticParam(&mStayAwayDist_s, "StayAwayDist");
}

bool ZokuchoSunazarashi::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3bcu, 0x1048e3b8u, 0x1017798cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10177914u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10177904u>>(type);
}

BOTW_EXPORT(0x029a648c, &ZokuchoSunazarashi::loadParams_);

BOTW_EXPORT(0x029a7990, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029a79d8, &ZokuchoSunazarashi::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
