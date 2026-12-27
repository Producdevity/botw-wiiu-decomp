// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChangeWeatherTagRoot.h"

#include <array>
#include <cstring>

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

void ChangeWeatherTagRoot::calc_() {
    void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
    void* mgr_d3ac = rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>());
    if (static_cast<u32>(fieldAt<be<u32>>(world_mgr, 0x53cu)) != 0u ||
        botw::abi::call<u32>(0x031ca674u, mgr_d3ac) != 0u) {
        virtualCall<void>(rawPtr(mActor), 0xe8u, 106u);
    }

    if (void* cur_d3ac = rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>())) {
        if (botw::abi::call<void*>(0x031cb9ecu, cur_d3ac) != nullptr) {
            void* sub_d3ac = botw::abi::call<void*>(
                0x031cb9ecu, rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>()));
            if ((static_cast<u32>(fieldAt<be<u32>>(sub_d3ac, 0x278u)) & 0x800u) != 0u) {
                return;
            }
        }
    }

    if (botw::abi::call<u32>(0x0339a0d0u, rawPtr(mActor)) == 0u) {
        botw::abi::call<void>(0x025380d4u, this);
        return;
    }

    botw::GuestLocal<gptr<const be<s32>>> weather_ptr{};
    botw::GuestLocal<gptr<const be<s32>>> weather_eff_ptr{};
    botw::GuestLocal<gptr<const be<s32>>> palette_ptr{};

    virtualCall<void>(rawPtr(mActor), 0xe8u, 106u);

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100d8ab4u>("Weather"));
        if (botw::abi::call<u32>(0x030e9ff4u, this, weather_ptr.ptr(), key.ptr()) != 0u &&
            static_cast<s32>(*rawPtr(*weather_ptr)) != -1) {
            const s32 weather = static_cast<s32>(*rawPtr(*weather_ptr));
            if (weather < 9) {
                botw::abi::call<void>(0x03679688u,
                                      rawPtr(botw::global_at<gptr<void>, 0x1047be88u>()), weather,
                                      1u, 1u, 0u);
            }
        }
    }

    auto get_world_sub = [](u32 idx) -> void* {
        void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
        if (static_cast<u32>(fieldAt<be<u32>>(mgr, 0x45cu)) > idx) {
            void* arr = rawPtr(fieldAt<gptr<void>>(mgr, 0x464u));
            return rawPtr(fieldAt<gptr<void>>(arr, idx * 4u));
        }
        return nullptr;
    };

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100d8abcu>("WeatherEff"));
        if (botw::abi::call<u32>(0x030e9ff4u, this, weather_eff_ptr.ptr(), key.ptr()) != 0u &&
            static_cast<s32>(*rawPtr(*weather_eff_ptr)) != -1) {
            const s32 weather_eff = static_cast<s32>(*rawPtr(*weather_eff_ptr));
            bool apply_eff = true;
            if (weather_eff == 6) {
                void* sub6 = get_world_sub(6u);
                if (static_cast<f32>(fieldAt<be<f32>>(sub6, 0x198u)) <
                    static_cast<f32>(botw::global_at<be<f32>, 0x100d8aa4u>())) {
                    apply_eff = false;
                }
            }
            if (apply_eff) {
                botw::abi::call<void>(0x036660ccu, get_world_sub(3u));
            }
        }
    }

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100d8ac8u>("PaletteSel"));
        if (botw::abi::call<u32>(0x030e9ff4u, this, palette_ptr.ptr(), key.ptr()) != 0u &&
            static_cast<s32>(*rawPtr(*palette_ptr)) != -1) {
            const s32 prev_palette = botw::abi::call<s32>(0x0364be24u, get_world_sub(6u));
            const s32 next_palette = static_cast<s32>(*rawPtr(*palette_ptr));
            botw::abi::call<void>(0x0364bde8u, get_world_sub(6u), next_palette);
            if (static_cast<s32>(*rawPtr(*palette_ptr)) == 8 && prev_palette != 8) {
                botw::abi::call<void>(0x02538088u, this);
            }
        }
    }

    if (const auto* psel_speed_ptr = rawPtr(mPSelSpeed_m)) {
        const s32 psel_speed = static_cast<s32>(*psel_speed_ptr);
        if (psel_speed > 0) {
            botw::abi::call<void>(0x0364c2bcu, get_world_sub(6u), psel_speed);
        }
    }

    const f32 sentinel_temp = static_cast<f32>(botw::global_at<be<f32>, 0x100d8aa8u>());
    const f32 temp_day = static_cast<f32>(*rawPtr(mTemperatureDay_m));
    const f32 temp_night = static_cast<f32>(*rawPtr(mTemperatureNight_m));
    if (temp_day < sentinel_temp || temp_night < sentinel_temp) {
        void* cur_world = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
        std::memcpy(&fieldAt<be<u32>>(cur_world, 0x5d8u), rawPtr(mTemperatureDay_m), sizeof(u32));
        fieldAt<be<u32>>(cur_world, 0x618u) = 4u;
        std::memcpy(&fieldAt<be<u32>>(cur_world, 0x5dcu), rawPtr(mTemperatureNight_m), sizeof(u32));
    }

    const f32 direct_day = static_cast<f32>(*rawPtr(mTemperatureDirectDay_m));
    if (direct_day < sentinel_temp) {
        botw::abi::call<void>(0x03679808u, rawPtr(botw::global_at<gptr<void>, 0x1047be88u>()),
                              direct_day);
    }

    const f32 direct_night = static_cast<f32>(*rawPtr(mTemperatureDirectNight_m));
    if (direct_night < sentinel_temp) {
        botw::abi::call<void>(0x03679850u, rawPtr(botw::global_at<gptr<void>, 0x1047be88u>()),
                              direct_night);
    }

    u8 cloud_off = 0u;
    std::memcpy(&cloud_off, rawPtr(mCloudShadowOff_m), sizeof(cloud_off));
    if (cloud_off != 0u) {
        fieldAt<u8>(get_world_sub(1u), 0x2191u) = 10u;
    }

    u8 thunder_off = 0u;
    std::memcpy(&thunder_off, rawPtr(mBluffThunderOff_m), sizeof(thunder_off));
    if (thunder_off != 0u) {
        fieldAt<be<u32>>(get_world_sub(3u), 0x35cu) = 10u;
    }

    const s32 ignited = static_cast<s32>(*rawPtr(mIgnitedLevel_m));
    if (ignited != 0) {
        botw::GuestLocal<std::array<be<u32>, 3>> pos_vec;
        const u32 zero_bits = static_cast<u32>(botw::global_at<be<u32>, 0x100d8aacu>());
        (*pos_vec)[0] = zero_bits;
        (*pos_vec)[1] = zero_bits;
        (*pos_vec)[2] = zero_bits;
        const f32 radius = static_cast<f32>(botw::global_at<be<f32>, 0x100d8ab0u>());
        botw::abi::call<void>(0x03679898u, rawPtr(botw::global_at<gptr<void>, 0x1047be88u>()),
                              ignited, pos_vec.ptr(), radius);
    }

    u8 fog_corr = 0u;
    std::memcpy(&fog_corr, rawPtr(mFogMinusCorrection_m), sizeof(fog_corr));
    if (fog_corr != 0u) {
        botw::abi::call<void>(0x0365df54u, get_world_sub(4u));
    }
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
BOTW_EXPORT(0x02538120, &ChangeWeatherTagRoot::calc_);
BOTW_EXPORT(0x025385b8, &ChangeWeatherTagRoot::loadParams_);

BOTW_EXPORT(0x025385b4, &ChangeWeatherTagRoot::leave_);

} // namespace uking::ai
