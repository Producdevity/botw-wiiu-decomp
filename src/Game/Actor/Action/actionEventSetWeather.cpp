// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetWeather.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetWeather::loadParams_() { getDynamicParam(&mWeatherType_d, "WeatherType"); }

bool EventSetWeather::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488580u, 0x10488584u, 0x100436e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100436d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100436c0u>>(type);
}

void EventSetWeather::calc_() {
    auto* gval_1 = detail::readGlobalPtr(0x1047be88u);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mWeatherType_d), 0x0);
    botw::abi::call<void>(0x03679688u, gval_1, val_2, 0x1u, 0x0u, 0x0u);
    detail::setFinished(this);
}

BOTW_EXPORT(0x021c2d50, &EventSetWeather::calc_);
BOTW_EXPORT(0x021c2c84, &constructAction<EventSetWeather, 0x10043704u>);
BOTW_EXPORT(0x021c2cf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c2da4, &EventSetWeather::loadParams_);
BOTW_EXPORT(0x021c31c0, &EventSetWeather::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
