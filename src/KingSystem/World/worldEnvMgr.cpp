// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/World/worldEnvMgr.h"
#include "botw/globals.h"

#include <cstring>

namespace ksys::world {

namespace {

[[maybe_unused]] sead::Color4f* color4fCtor(sead::Color4f* self, f32 r, f32 g, f32 b, f32 a) {
    if (!self) {
        self = botw::abi::call<sead::Color4f*>(agl::utl::kOperatorNew,
                                               static_cast<u32>(sizeof(sead::Color4f)));
        if (!self)
            return nullptr;
    }
    self->r = r;
    self->g = g;
    self->b = b;
    self->a = a;
    return self;
}

template <typename T>
void paramInitScalar(agl::utl::Parameter<T>* self, const be<T>* value, const sead::SafeString* name,
                     const sead::SafeString* label, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    if constexpr (std::is_same_v<T, bool>) {
        u8 raw{};
        std::memcpy(&raw, value, 1);
        std::memcpy(&self->mValue, &raw, 1);
    } else if constexpr (std::is_same_v<T, f32>) {
        self->mValue = static_cast<f32>(static_cast<f64>(static_cast<f32>(*value)));
    } else {
        self->mValue = static_cast<T>(*value);
    }
}

[[maybe_unused]] void paramInitColor(agl::utl::Parameter<sead::Color4f>* self,
                                     const sead::Color4f* value, const sead::SafeString* name,
                                     const sead::SafeString* label, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    std::memcpy(&self->mValue, value, sizeof(sead::Color4f));
}

bool worldInfoHasBeenLoaded() {
#if BOTW_GUEST_LAYOUT
    const u8* mgr = botw::global_at<gptr<u8>, 0x1047be88u>();
    return mgr[0x648] != 0u;
#else
    return false;
#endif
}

template <typename T>
void initParam(agl::utl::Parameter<T>& param, const T& value, const char* name,
               agl::utl::IParameterObj* obj, const char* meta = "") {
    param.init(value, name, "", meta, obj);
}

void initColorParam(agl::utl::Parameter<sead::Color4f>& param, f32 r, f32 g, f32 b, f32 a,
                    const char* name, agl::utl::IParameterObj* obj) {
    sead::Color4f color;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    param.init(color, name, "", "", obj);
}

template <typename T>
void initParamAddr(agl::utl::Parameter<T>& param, const T& value, const char* name, u32 guest_addr,
                   agl::utl::IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
    (void)name;
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(guest_addr));
    botw::GuestLocal<sead::SafeString> ss_label(botw::guest_rodata_cstr(""));
    botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(""));
    param.initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
    param.mValue = value;
#else
    (void)guest_addr;
    param.init(value, name, "", "", obj);
#endif
}

void initColorParamAddr(agl::utl::Parameter<sead::Color4f>& param, f32 r, f32 g, f32 b, f32 a,
                        const char* name, u32 guest_addr, agl::utl::IParameterObj* obj) {
    sead::Color4f color;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    initParamAddr(param, color, name, guest_addr, obj);
}

} // namespace

void EnvMgr::initEnvAttribute(s32 idx) {
    EnvAttribute& attr = (static_cast<u32>(idx) < static_cast<u32>(NumEnvAttributes))
                             ? mEnvAttributes[idx]
                             : mEnvAttributes[0];
    if (worldInfoHasBeenLoaded())
        return;

    auto* obj = &attr.obj;
    initParam(attr.DifUse, false, "DifUse", obj);
    initParam(attr.DifXang, 0.0f, "DifXang", obj);
    initParam(attr.DifYang, 0.0f, "DifYang", obj);
    initParam(attr.PaletteSel00, 8 * idx, "PaletteSel00", obj);
    initParam(attr.PaletteSel01, 8 * idx + 1, "PaletteSel01", obj);
    initParam(attr.PaletteSel02, 8 * idx + 2, "PaletteSel02", obj);
    initParam(attr.PaletteSel03, 8 * idx + 3, "PaletteSel03", obj);
    initParam(attr.PaletteSel04, 8 * idx + 4, "PaletteSel04", obj);
    initParam(attr.PaletteSel05, 8 * idx + 5, "PaletteSel05", obj);
    initParam(attr.PaletteSel06, 8 * idx + 6, "PaletteSel06", obj);
    initParam(attr.PaletteSel07, 8 * idx + 7, "PaletteSel07", obj);
}

void EnvMgr::initEnvPalette(s32 idx) {
    EnvPalette& pal = (static_cast<u32>(idx) < static_cast<u32>(NumEnvPalettes)) ? mEnvPalettes[idx]
                                                                                 : mEnvPalettes[0];
    if (worldInfoHasBeenLoaded())
        return;

    auto* obj = &pal.obj;
    initColorParam(pal.BgDifColor, 1.0f, 0.894f, 0.68f, 0.0f, "BgDifColor", obj);
    initParam(pal.BgDifIntencity, 8.0f, "BgDifIntencity", obj);
    initColorParam(pal.FogColor, 0.535f, 0.763f, 0.568f, 0.4f, "FogColor", obj);
    initParam(pal.FogStart, 0.0f, "FogStart", obj);
    initParam(pal.FogEnd, 600.0f, "FogEnd", obj);
    initColorParam(pal.YFogColor, 1.288f, 0.992f, 0.178f, 0.8f, "YFogColor", obj);
    initParam(pal.YFogStart, 0.0f, "YFogStart", obj);
    initParam(pal.SkySunColorNoUse, 1u, "SkySunColorNoUse", obj);
    initColorParam(pal.SkySunColor, 1.0f, 0.894f, 0.68f, 10.0f, "SkySunColor", obj);
    initParam(pal.SkyIsotropicfade, 0.0f, "SkyIsotropicfade", obj);
    initParam(pal.SfParam_near, 0.0f, "SfParam_near", obj);
    initParam(pal.SfParam_attenuation, 15.0f, "SfParam_attenuation", obj);
    initParam(pal.SfParam_horizontal, 2.4f, "SfParam_horizontal", obj);
    initParam(pal.afParam_attenuationForGrd, 2.5f, "afParam_attenuationForGrd", obj);
    initParam(pal.afParam_attenuationForSky, 0.25f, "afParam_attenuationForSky", obj);
    initParam(pal.SkyRParam_rayleigh_amplifier, 1.0f, "SkyRParam_rayleigh_amplifier", obj);
    initParam(pal.SkyRParam_mie_symmetricalProperty, 0.8f, "SkyRParam_mie_symmetricalProperty",
              obj);
    initParam(pal.SkyRParam_mie_amplifier, 2.0f, "SkyRParam_mie_amplifier", obj);
    initParam(pal.AmplifierForEnvMap, 5.0f, "AmplifierForEnvMap", obj);
    initColorParam(pal.cloud.Cloud0_ColorBase, 0.956f, 0.643137f, 0.0f, 0.835f, "Cloud0_ColorBase",
                   obj);
    initParam(pal.cloud.Cloud0_IntencityBase, 0.376f, "Cloud0_IntencityBase", obj);
    initColorParam(pal.cloud.Cloud0_ColorHilight, 0.8f, 0.92f, 0.557f, 1.0f, "Cloud0_ColorHilight",
                   obj);
    initParam(pal.cloud.Cloud0_IntencityHilight, 11.76f, "Cloud0_IntencityHilight", obj);
    initColorParam(pal.cloud.Cloud0_ColorShadow, 0.44f, 0.577f, 0.61f, 1.0f, "Cloud0_ColorShadow",
                   obj);
    initParam(pal.cloud.Cloud0_IntencityShadow, 1.0f, "Cloud0_IntencityShadow", obj);
    initColorParam(pal.cloud.Cloud0_ColorBackLight, 1.0f, 0.95f, 0.645f, 1.0f,
                   "Cloud0_ColorBackLight", obj);
    const u32 i = static_cast<u32>(idx - 8);
    initParam(pal.Cloud0_BacklightPower, i < 8u ? 1.2f : 1.6f, "Cloud0_BacklightPower", obj);
    initColorParam(pal.cloud.Cloud1_ColorBase, 1.0f, 1.0f, 1.0f, 1.0f, "Cloud1_ColorBase", obj);
    initParam(pal.cloud.Cloud1_IntencityBase, 0.0f, "Cloud1_IntencityBase", obj);
    initColorParam(pal.cloud.Cloud1_ColorHilight, 1.0f, 1.0f, 1.0f, 1.0f, "Cloud1_ColorHilight",
                   obj);
    initParam(pal.cloud.Cloud1_IntencityHilight, 0.0f, "Cloud1_IntencityHilight", obj);
    initColorParam(pal.cloud.Cloud1_ColorShadow, 1.0f, 1.0f, 1.0f, 1.0f, "Cloud1_ColorShadow", obj);
    initParam(pal.cloud.Cloud1_IntencityShadow, 0.0f, "Cloud1_IntencityShadow", obj);
    initColorParam(pal.cloud.Cloud1_ColorBackLight, 1.0f, 1.0f, 1.0f, 1.0f, "Cloud1_ColorBackLight",
                   obj);
    initParam(pal.Cloud1_BacklightPower, i < 8u ? 1.2f : 1.6f, "Cloud1_BacklightPower", obj);
    initColorParam(pal.cloud.Cloud2_ColorBase, 1.0f, 0.91f, 0.72f, 1.0f, "Cloud2_ColorBase", obj);
    initParam(pal.cloud.Cloud2_IntencityBase, 1.0f, "Cloud2_IntencityBase", obj);
    initColorParam(pal.cloud.Cloud2_ColorHilight, 1.0f, 0.91f, 0.72f, 1.0f, "Cloud2_ColorHilight",
                   obj);
    initParam(pal.cloud.Cloud2_IntencityHilight, 48.0f, "Cloud2_IntencityHilight", obj);
    initColorParam(pal.cloud.Cloud2_ColorShadow, 0.0f, 0.541f, 0.437f, 0.994f, "Cloud2_ColorShadow",
                   obj);
    initParam(pal.cloud.Cloud2_IntencityShadow, 2.0f, "Cloud2_IntencityShadow", obj);
    initColorParam(pal.cloud.Cloud2_ColorBackLight, 0.0f, 0.0f, 0.0f, 0.0f, "Cloud2_ColorBackLight",
                   obj);
    initParam(pal.Cloud2_BacklightPower, i < 8u ? 1.2f : 1.6f, "Cloud2_BacklightPower", obj);
    initParam(pal.Cloud2NoUse, 1u, "Cloud2NoUse", obj);
    initParam(pal.CloudShadowOnOff, true, "CloudShadowOnOff", obj);
    initParam(pal.BloomOffsetStart, 19999.0f, "BloomOffsetStart", obj);
    initParam(pal.BloomOffsetEnd, 20000.0f, "BloomOffsetEnd", obj);
    initParam(pal.BloomOffset, 2.0f, "BloomOffset", obj);
    initParam(pal.BloomClampedLuminance, 64.0f, "BloomClampedLuminance", obj);
    initParam(pal.BloomThreshhold, 2.0f, "BloomThreshhold", obj);
    initParam(pal.BloomIntencity, 0.1f, "BloomIntencity", obj);
    initParam(pal.VolumeMaskColorNoUse, 1u, "VolumeMaskColorNoUse", obj);
    initColorParam(pal.VolumeMaskColor, 1.0f, 1.0f, 1.0f, 1.0f, "VolumeMaskColor", obj);
    initParam(pal.VolumeMaskIntencity, 1.0f, "VolumeMaskIntencity", obj);
    initParam(pal.AmbientIntencity, 1.0f, "AmbientIntencity", obj);
    initParam(pal.Exposure, 0.0f, "Exposure", obj);
}

void EnvMgr::initWeatherInfluence(s32 idx) {
    WeatherInfluence& entry = (static_cast<u32>(idx) < static_cast<u32>(NumWeatherInfluences))
                                  ? mWeatherInfluences[idx]
                                  : mWeatherInfluences[0];
    if (worldInfoHasBeenLoaded())
        return;

    auto* obj = &entry.obj;
    initColorParam(entry.FeatureColor, 1.0f, 1.0f, 1.0f, 1.0f, "FeatureColor", obj);
    initColorParam(entry.FeatureFogColor, 1.0f, 1.0f, 1.0f, 1.0f, "FeatureFogColor", obj);
    initParam(entry.CalcRayleigh, 1.0f, "CalcRayleigh", obj, "Min=0.0f, Max=2.0f");
    initParam(entry.CalcMieSymmetrical, 1.0f, "CalcMieSymmetrical", obj, "Min=0.0f, Max=10.0f");
    initParam(entry.CalcMie, 1.0f, "CalcMie", obj, "Min=0.0f, Max=100.0f");
    initParam(entry.CalcVolumeMaskIntencity, 1.0f, "CalcVolumeMaskIntencity", obj,
              "Min=0.0f, Max=20.0f");
    initParam(entry.BloomThreshhold, 1.0f, "BloomThreshhold", obj, "Min=0.0f, Max=2.0f");
    initParam(entry.BloomIntencity, 1.0f, "BloomIntencity", obj, "Min=0.0f, Max=2.0f");
    initParam(entry.AddMoisture, 0.0f, "AddMoisture", obj, "Min=0.0f, Max=100.0f");
}

void EnvMgr::initRemains(s32 idx) {
    Remains& entry =
        (static_cast<u32>(idx) < static_cast<u32>(NumRemains)) ? mRemains[idx] : mRemains[0];
    if (worldInfoHasBeenLoaded())
        return;

    auto* obj = &entry.obj;
    initColorParam(entry.FeatureColor, 1.0f, 1.0f, 1.0f, 1.0f, "FeatureColor", obj);
    initColorParam(entry.FeatureFogColor, 1.0f, 1.0f, 1.0f, 1.0f, "FeatureFogColor", obj);
    initParam(entry.AddFog_near, 0.0f, "AddFog_near", obj);
    initParam(entry.AddFog_far, 300.0f, "AddFog_far", obj);
    initParam(entry.AddFog_ratio, 0.0f, "AddFog_ratio", obj);
    initParam(entry.SfParam_near, 0.0f, "SfParam_near", obj);
    initParam(entry.SfParam_attenuation, 0.0f, "SfParam_attenuation", obj);
    initParam(entry.CalcRayleigh, 1.0f, "CalcRayleigh", obj);
    initParam(entry.CalcMieSymmetrical, 1.0f, "CalcMieSymmetrical", obj);
    initParam(entry.CalcMie, 1.0f, "CalcMie", obj);
    initParam(entry.BloomThreshhold, 1.0f, "BloomThreshhold", obj);
    initParam(entry.BloomIntencity, 1.0f, "BloomIntencity", obj);
    initParam(entry.CalcVolumeMaskIntencity, 1.0f, "CalcVolumeMaskIntencity", obj);
}

void EnvMgr::initIndoorPalette() {
    if (worldInfoHasBeenLoaded())
        return;

    auto* obj = &mIndoorPalette.obj;
    initColorParam(mIndoorPalette.FeatureColor, 0.5f, 0.342f, 0.274f, 0.175f, "FeatureColor", obj);
    initParam(mIndoorPalette.CalcVolumeMaskIntencity, 2.0f, "CalcVolumeMaskIntencity", obj);
    initParam(mIndoorPalette.BloomClampedLuminance, 64.0f, "BloomClampedLuminance", obj);
    initParam(mIndoorPalette.BloomThreshhold, 2.0f, "BloomThreshhold", obj);
    initParam(mIndoorPalette.BloomIntencity, 3.0f, "BloomIntencity", obj);
    initParam(mIndoorPalette.IndoorFogRatio, 0.175f, "IndoorFogRatio", obj);
    initParam(mIndoorPalette.IndoorFogStart, 5.0f, "IndoorFogStart", obj);
    initParam(mIndoorPalette.IndoorFogEnd, 15.0f, "IndoorFogEnd", obj);
    initParam(mIndoorPalette.attenuationForGrd, 0.75f, "attenuationForGrd", obj);
}

void EnvMgr::initEnvPaletteStatic() {
    if (worldInfoHasBeenLoaded())
        return;

    auto* obj = &mEnvPaletteStatic.obj;
    initParamAddr(mEnvPaletteStatic.rayleigh_baseHeigh, 20.0f, "rayleigh_baseHeigh", 0x103000d4u,
                  obj);
    initParamAddr(mEnvPaletteStatic.mie_baseHeight, 2.0f, "mie_baseHeight", 0x103000e8u, obj);
    initParamAddr(mEnvPaletteStatic.mie_scatteringCoeff, 0.0018f, "mie_scatteringCoeff",
                  0x10300044u, obj);
    initParamAddr(mEnvPaletteStatic.mie_symmetricalPropert, 0.8f, "mie_symmetricalPropert",
                  0x103000f8u, obj);
    initParamAddr(mEnvPaletteStatic.YFogEnd, 160.0f, "YFogEnd", 0x10300028u, obj);
    initParamAddr(mEnvPaletteStatic.SfParam_far, 24000.0f, "SfParam_far", 0x10300058u, obj);
    initParamAddr(mEnvPaletteStatic.SfParam_density, 0.85f, "SfParam_density", 0x10300034u, obj);
    initParamAddr(mEnvPaletteStatic.BloomComposeColorNoUse_8_8, 0u, "BloomComposeColorNoUse_8_8",
                  0x10300110u, obj);
    initColorParamAddr(mEnvPaletteStatic.BloomLayerColor_8_8, 1.0f, 1.0f, 1.0f, 0.5f,
                       "BloomLayerColor_8_8", 0x10300064u, obj);
    initParamAddr(mEnvPaletteStatic.BloomLayerColorNoUse_16_16, 0u, "BloomLayerColorNoUse_16_16",
                  0x1030012cu, obj);
    initColorParamAddr(mEnvPaletteStatic.BloomLayerColor_16_16, 1.0f, 1.0f, 1.0f, 1.0f,
                       "BloomLayerColor_16_16", 0x10300078u, obj);
    initParamAddr(mEnvPaletteStatic.BloomLayerColorNoUse_32_32, 1u, "BloomLayerColorNoUse_32_32",
                  0x10300148u, obj);
    initColorParamAddr(mEnvPaletteStatic.BloomLayerColor_32_32, 1.0f, 1.0f, 1.0f, 1.0f,
                       "BloomLayerColor_32_32", 0x10300090u, obj);
    initParamAddr(mEnvPaletteStatic.BloomLayerColorNoUse_64_64, 1u, "BloomLayerColorNoUse_64_64",
                  0x10300164u, obj);
    initColorParamAddr(mEnvPaletteStatic.BloomLayerColor_64_64, 1.0f, 1.0f, 1.0f, 0.0f,
                       "BloomLayerColor_64_64", 0x103000a8u, obj);
    initColorParamAddr(mEnvPaletteStatic.BloomComposeColor, 1.0f, 1.0f, 1.0f, 1.0f,
                       "BloomComposeColor", 0x103000c0u, obj);
}

BOTW_EXPORT(0x0363d3f4, &EnvMgr::initEnvAttribute);
BOTW_EXPORT(0x0363d76c, &EnvMgr::initEnvPalette);
BOTW_EXPORT(0x0363ef20, &EnvMgr::initWeatherInfluence);
BOTW_EXPORT(0x0363f270, &EnvMgr::initRemains);
BOTW_EXPORT(0x0363f6b4, &EnvMgr::initIndoorPalette);
BOTW_EXPORT(0x0363f9dc, &EnvMgr::initEnvPaletteStatic);
BOTW_EXPORT(0x0364cbb8, &color4fCtor);
BOTW_EXPORT(0x0364cc6c, &paramInitScalar<bool>);
BOTW_EXPORT(0x0364cd58, &paramInitScalar<u32>);
BOTW_EXPORT(0x0364cdec, &paramInitScalar<f32>);
BOTW_EXPORT(0x0364ce9c, &paramInitColor);

} // namespace ksys::world
