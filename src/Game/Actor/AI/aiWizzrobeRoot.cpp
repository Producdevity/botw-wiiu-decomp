// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WizzrobeRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mMagicTargetIdx_s, "MagicTargetIdx");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mStopASName_s, "StopASName");
    getAITreeVariable(&mWizzrobeMagicWeatherUnit_a, "WizzrobeMagicWeatherUnit");
}

bool WizzrobeRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e31cu, 0x1048e318u, 0x10174834u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x101747f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101747e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1017476cu>>(type);
}

BOTW_EXPORT(0x02988614, &WizzrobeRoot::loadParams_);

BOTW_EXPORT(0x02988a58, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02988c80, &WizzrobeRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
