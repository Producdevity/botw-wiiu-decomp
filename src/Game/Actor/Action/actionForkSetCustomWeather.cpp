// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSetCustomWeather.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::action {

void ForkSetCustomWeather::calc_() {
    if (auto* mgr = getWorldMgr(); mgr != nullptr)
        botw::abi::call<void>(0x03679688u, mgr, static_cast<s32>(*mWeatherType_s), 1u, 1u, 0u);
}

void ForkSetCustomWeather::loadParams_() { getStaticParam(&mWeatherType_s, "WeatherType"); }

bool ForkSetCustomWeather::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d9cu, 0x10488da0u, 0x10058da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10058d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10058d88u>>(type);
}

BOTW_EXPORT(0x0221d610, &constructAction<ForkSetCustomWeather, 0x10058dccu>);
BOTW_EXPORT(0x0221d67c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221d6dc, &ForkSetCustomWeather::calc_);
BOTW_EXPORT(0x0221d70c, &ForkSetCustomWeather::loadParams_);
BOTW_EXPORT(0x0221d82c, &ForkSetCustomWeather::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
