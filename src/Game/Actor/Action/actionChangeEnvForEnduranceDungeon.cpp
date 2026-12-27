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

void ChangeEnvForEnduranceDungeon::calc_() {
    if (botw::abi::call<u32>(0x0339a0d0u, detail::ptrOf(mActor)) == 0u) {
        detail::writeField<u8>(this, 0x10, static_cast<u8>(1u));
        return;
    }

    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x35c);

    const s32 weather = static_cast<s32>(*detail::ptrOf(mWeather_m));
    if (weather != -1)
        botw::abi::call<ksys::act::ai::ActionBase*>(0x02136434u, this, static_cast<u32>(weather));

    botw::abi::call<void>(0x0213648cu, this, static_cast<s32>(*detail::ptrOf(mTimeForSkyEnv_m)));

    auto getMgrEntry = [](const void* mgr, u32 idx) -> void* {
        if (detail::readField<u32>(mgr, 0x45c) <= idx)
            return nullptr;
        void* items = detail::readPtr(mgr, 0x464);
        return detail::readPtr(items, static_cast<s32>(idx * 4u));
    };

    botw::GuestLocal<gptr<const be<s32>>> weather_eff{};
    botw::GuestLocal<gptr<const be<s32>>> palette_sel{};

    if (getMapUnitParam(weather_eff.ptr(), "WeatherEff") &&
        static_cast<s32>(*detail::ptrOf(*weather_eff)) != -1) {
        const s32 eff = static_cast<s32>(*detail::ptrOf(*weather_eff));
        const void* mgr = detail::readGlobalPtr(0x1047be88u);
        if (eff != 6 || !(detail::readField<f32>(getMgrEntry(mgr, 6u), 0x198) < 1.0f)) {
            botw::abi::call<void>(0x036660ccu, getMgrEntry(mgr, 3u), eff);
        }
    }

    if (getMapUnitParam(palette_sel.ptr(), "PaletteSel") &&
        static_cast<s32>(*detail::ptrOf(*palette_sel)) != -1) {
        const void* mgr = detail::readGlobalPtr(0x1047be88u);
        botw::abi::call<void>(0x0364be24u, getMgrEntry(mgr, 6u));
        botw::abi::call<void>(0x0364bde8u, getMgrEntry(detail::readGlobalPtr(0x1047be88u), 6u),
                              static_cast<s32>(*detail::ptrOf(*palette_sel)));
    }

    botw::abi::call<void>(0x0364c2bcu, getMgrEntry(detail::readGlobalPtr(0x1047be88u), 6u), 2u);

    const f32 day_temp = static_cast<f32>(*detail::ptrOf(mTemperatureDirectDay_m));
    if (day_temp < 99999.0f)
        botw::abi::call<void>(0x03679808u, detail::readGlobalPtr(0x1047be88u), day_temp);

    const f32 night_temp = static_cast<f32>(*detail::ptrOf(mTemperatureDirectNight_m));
    if (night_temp < 99999.0f)
        botw::abi::call<void>(0x03679850u, detail::readGlobalPtr(0x1047be88u), night_temp);

    const s32 ignited = static_cast<s32>(*detail::ptrOf(mIgnitedLevel_m));
    if (ignited != 0) {
        botw::GuestLocal<be<u32>> hash_id(0u);
        botw::GuestCString hash_key_cs("HashId");
        botw::GuestLocal<sead::SafeString> hash_key(hash_key_cs.cstr());
        const bool is_special =
            botw::abi::call<u32>(0x03420c1cu, detail::fieldPtr(detail::ptrOf(mActor), 0x40c),
                                 hash_id.ptr(), hash_key.ptr()) != 0u &&
            static_cast<u32>(*hash_id) == 0x457b9f31u;
        botw::GuestLocal<sead::Vector3f> pos{};
        if (is_special) {
            pos->x = -3350.0f;
            pos->y = 300.0f;
            pos->z = -2450.0f;
            botw::abi::call<void>(0x03679898u, detail::readGlobalPtr(0x1047be88u), ignited,
                                  pos.ptr(), 125.0f);
        } else {
            pos->x = 0.0f;
            pos->y = 0.0f;
            pos->z = 0.0f;
            botw::abi::call<void>(0x03679898u, detail::readGlobalPtr(0x1047be88u), ignited,
                                  pos.ptr(), -1.0f);
        }
    }
}

BOTW_EXPORT(0x02136414, &ChangeEnvForEnduranceDungeon::enter_);
BOTW_EXPORT(0x02136504, &ChangeEnvForEnduranceDungeon::calc_);
BOTW_EXPORT(0x02136aa4, &ChangeEnvForEnduranceDungeon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021363b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0213640c, &ChangeEnvForEnduranceDungeon::init_);
BOTW_EXPORT(0x02136898, &ChangeEnvForEnduranceDungeon::leave_);
BOTW_EXPORT(0x0213689c, &ChangeEnvForEnduranceDungeon::loadParams_);

} // namespace uking::action
