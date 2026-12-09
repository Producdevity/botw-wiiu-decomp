// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSunazarashiRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SunazarashiRoot::loadParams_() {
    botw::abi::call<void>(0x027fc594u, this); // uking::ai::PreyRoot::loadParams_
    getStaticParam(&mStunNoiseLevel_s, "StunNoiseLevel");
    getStaticParam(&mClashSpeed_s, "ClashSpeed");
    getStaticParam(&mClashAngle_s, "ClashAngle");
    getStaticParam(&mEnableHangAlways_s, "EnableHangAlways");
    getMapUnitParam(&mForbidSystemDeleteDistance_m, "ForbidSystemDeleteDistance");
    getAITreeVariable(&mSunazarashiReturnPos_a, "SunazarashiReturnPos");
}

void SunazarashiRoot::leave_() { botw::abi::call<void>(0x027fc514u, this); }

bool SunazarashiRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd28u, 0x1048dd24u, 0x1016107cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x1016101cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016100cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160ffcu>>(type);
}

BOTW_EXPORT(0x02908d34, &SunazarashiRoot::loadParams_);

BOTW_EXPORT(0x02908d30, &SunazarashiRoot::leave_);
BOTW_EXPORT(0x02909e28, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02909e84, &SunazarashiRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
