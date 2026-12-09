// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeatherReactionCheck.h"

namespace uking::ai {

bool WeatherReactionCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e28cu, 0x1048e290u, 0x10171f08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10171ef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10171ee8u>>(type);
}

bool WeatherReactionCheck::init_(sead::Heap* heap) { return true; }

void WeatherReactionCheck::loadParams_() {
    getStaticParam(&mRandTime_s, "RandTime");
    getStaticParam(&mIsReactionRain_s, "IsReactionRain");
    getStaticParam(&mIsReactionSnow_s, "IsReactionSnow");
    getStaticParam(&mIsReturnNormal_s, "IsReturnNormal");
    getStaticParam(&mIsForceChangeable_s, "IsForceChangeable");
}

BOTW_EXPORT(0x02974924, &WeatherReactionCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02974230, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02974284, &WeatherReactionCheck::init_);
BOTW_EXPORT(0x02974794, &WeatherReactionCheck::loadParams_);

} // namespace uking::ai
