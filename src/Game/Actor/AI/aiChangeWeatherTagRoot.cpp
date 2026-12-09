// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChangeWeatherTagRoot.h"

namespace uking::ai {

bool ChangeWeatherTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b754u, 0x1048b758u, 0x100d8878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d8868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d8858u>>(type);
}

bool ChangeWeatherTagRoot::init_(sead::Heap* heap) { return true; }

void ChangeWeatherTagRoot::loadParams_() {
    getMapUnitParam(&mWeather_m, "Weather");
    getMapUnitParam(&mWeatherEff_m, "WeatherEff");
    getMapUnitParam(&mPaletteSel_m, "PaletteSel");
    getMapUnitParam(&mPSelSpeed_m, "PSelSpeed");
    getMapUnitParam(&mIgnitedLevel_m, "IgnitedLevel");
    getMapUnitParam(&mTemperatureDay_m, "TemperatureDay");
    getMapUnitParam(&mTemperatureNight_m, "TemperatureNight");
    getMapUnitParam(&mTemperatureDirectDay_m, "TemperatureDirectDay");
    getMapUnitParam(&mTemperatureDirectNight_m, "TemperatureDirectNight");
    getMapUnitParam(&mCloudShadowOff_m, "CloudShadowOff");
    getMapUnitParam(&mBluffThunderOff_m, "BluffThunderOff");
    getMapUnitParam(&mFogMinusCorrection_m, "FogMinusCorrection");
}

void ChangeWeatherTagRoot::leave_() { botw::abi::call<void>(0x025380d4u, this); }

BOTW_EXPORT(0x02539024, &ChangeWeatherTagRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025390e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02537f84, &ChangeWeatherTagRoot::init_);
BOTW_EXPORT(0x025385b8, &ChangeWeatherTagRoot::loadParams_);

BOTW_EXPORT(0x025385b4, &ChangeWeatherTagRoot::leave_);

} // namespace uking::ai
