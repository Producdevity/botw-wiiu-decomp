// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChangeWeatherTagRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool ChangeWeatherTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b754u, 0x1048b758u, 0x100d8878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d8868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d8858u>>(type);
}

bool ChangeWeatherTagRoot::init_(sead::Heap* heap) { return true; }

void ChangeWeatherTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct InlineParamPackBuf {
        u8 mEntries[52 * 32]{};
        be<s32> mCount{};
    };
    BOTW_CHECK_SIZE(InlineParamPackBuf, 0x684);

    botw::GuestLocal<InlineParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x02538e84u);
    pack->mCount = 0;

    botw::GuestLocal<sead::SafeString> key1(rodataStr<0x100d8a90u>("TemperatureDay"));
    botw::abi::call<void>(0x030ec75cu, pack.ptr(), key1.ptr(), -1,
                          static_cast<f32>(*rawPtr(mTemperatureDay_m)));

    botw::GuestLocal<sead::SafeString> key2(rodataStr<0x100d8a7cu>("TemperatureNight"));
    botw::abi::call<void>(0x030ec75cu, pack.ptr(), key2.ptr(), -1,
                          static_cast<f32>(*rawPtr(mTemperatureNight_m)));

    mField50 = 0u;
    aiChangeChildRaw(this, rodataStr<0x100d8a74u>("通知"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    virtualCall<void>(rawPtr(mActor), 0xe8u, 106u);
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02538f20u, 0u, 0u);
}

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
BOTW_EXPORT(0x02537f8c, &ChangeWeatherTagRoot::enter_);
BOTW_EXPORT(0x025385b8, &ChangeWeatherTagRoot::loadParams_);

BOTW_EXPORT(0x025385b4, &ChangeWeatherTagRoot::leave_);

} // namespace uking::ai
