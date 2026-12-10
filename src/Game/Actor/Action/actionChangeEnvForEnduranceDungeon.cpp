// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeEnvForEnduranceDungeon.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ChangeEnvForEnduranceDungeon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b98u, 0x10487b9cu, 0x10029d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029d38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029d28u>>(type);
}

bool ChangeEnvForEnduranceDungeon::init_(sead::Heap* heap) { return true; }

void ChangeEnvForEnduranceDungeon::leave_() {}

void ChangeEnvForEnduranceDungeon::loadParams_() {
    getMapUnitParam(&mWeather_m, "Weather");
    getMapUnitParam(&mIgnitedLevel_m, "IgnitedLevel");
    getMapUnitParam(&mWeatherEff_m, "WeatherEff");
    getMapUnitParam(&mPaletteSel_m, "PaletteSel");
    getMapUnitParam(&mTimeForSkyEnv_m, "TimeForSkyEnv");
    getMapUnitParam(&mTemperatureDirectDay_m, "TemperatureDirectDay");
    getMapUnitParam(&mTemperatureDirectNight_m, "TemperatureDirectNight");
}

void ChangeEnvForEnduranceDungeon::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::writeField<u8>(this, 0x10, static_cast<u8>(1u));
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x35c, params);
}

BOTW_EXPORT(0x02136414, &ChangeEnvForEnduranceDungeon::enter_);
BOTW_EXPORT(0x02136aa4, &ChangeEnvForEnduranceDungeon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021363b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0213640c, &ChangeEnvForEnduranceDungeon::init_);
BOTW_EXPORT(0x02136898, &ChangeEnvForEnduranceDungeon::leave_);
BOTW_EXPORT(0x0213689c, &ChangeEnvForEnduranceDungeon::loadParams_);

} // namespace uking::action
