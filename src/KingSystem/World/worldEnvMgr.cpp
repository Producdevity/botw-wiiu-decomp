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

#if BOTW_GUEST_LAYOUT
constexpr u32 kWorldSubsystemBaseCtor = 0x03670ef0u;
constexpr u32 kVecCtor = 0x0420cbd8u;
constexpr u32 kInitBloodMoonDefaults = 0x0363d0b8u;
constexpr u32 kEnvMgrReset = 0x0363d104u;
constexpr u32 kDestroyTrivialObject = 0x0364cb2cu;
constexpr u32 kConstructSafeString = 0x0364cb68u;
constexpr u32 kSafeArrayAtCloud = 0x0364e12cu;
constexpr u32 kSafeArrayAtBacklight = 0x0364e140u;

constexpr u32 kEnvMgrVtable08 = 0x1030079cu;
constexpr u32 kEnvMgrVtable0c = 0x10300804u;
constexpr u32 kParamF32Vtable = 0x102ff544u;
constexpr u32 kParamU32Vtable = 0x102ff4b4u;
constexpr u32 kParamColorVtable = 0x102ff5d4u;
constexpr u32 kParamObjVtable = 0x102ff664u;

constexpr u32 kParamU32ArrayElemCtor = 0x0364cfd8u;
constexpr u32 kParamColorArrayElemCtor = 0x0364d04cu;
constexpr u32 kEnvPaletteElemCtor = 0x0364d380u;
constexpr u32 kCdanAddFogElemCtor = 0x0364d9acu;
constexpr u32 kEnvAttributeElemCtor = 0x0364da60u;
constexpr u32 kWeatherInfluenceElemCtor = 0x0364dc68u;
constexpr u32 kRemainsElemCtor = 0x0364de78u;

template <typename T> T* guestAddressOf(T& field) {
    return botw::guest_to_host<T>(botw::host_to_guest(&field));
}

template <typename T> T* allocateIfNull(T* self) {
    return self ? self : botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
}

void constructDefaultColor4f(sead::Color4f& field) {
    auto* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    self->r = 0.0f;
    self->g = 0.0f;
    self->b = 0.0f;
    self->a = 1.0f;
}

template <typename T> void constructParamScalar(agl::utl::Parameter<T>& field, u32 vtable) {
    auto* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, self);
    self->mVtable = gptr<const void>::from_raw(vtable);
}

void constructParamColor(agl::utl::Parameter<sead::Color4f>& field) {
    auto* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, self);
    self->mVtable = gptr<const void>::from_raw(kParamColorVtable);
    constructDefaultColor4f(self->mValue);
}

template <typename T> void constructTransition(T& field) {
    auto* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    self->progress = 0.0f;
    self->current = 0;
    self->prev = 0;
}

void constructEnvPaletteStatic(EnvMgr::EnvPaletteStatic& field) {
    auto* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    constructParamScalar(self->rayleigh_baseHeigh, kParamF32Vtable);
    constructParamScalar(self->mie_baseHeight, kParamF32Vtable);
    constructParamScalar(self->mie_scatteringCoeff, kParamF32Vtable);
    constructParamScalar(self->mie_symmetricalPropert, kParamF32Vtable);
    constructParamScalar(self->YFogEnd, kParamF32Vtable);
    constructParamScalar(self->SfParam_far, kParamF32Vtable);
    constructParamScalar(self->SfParam_density, kParamF32Vtable);
    botw::abi::call<void>(kVecCtor, guestAddressOf(self->BloomComposeColorNoUse_8_8), 4u, 0x10u,
                          kParamU32ArrayElemCtor);
    botw::abi::call<void>(kVecCtor, guestAddressOf(self->BloomLayerColor_8_8), 4u, 0x1cu,
                          kParamColorArrayElemCtor);
    constructParamScalar(self->_200, kParamU32Vtable);
    constructParamColor(self->BloomComposeColor);
    auto* const obj = guestAddressOf(self->obj);
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, obj);
    obj->mVtable = gptr<const void>::from_raw(kParamObjVtable);
}

void constructIndoorPalette(EnvMgr::IndoorPalette& field) {
    auto* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    constructParamColor(self->FeatureColor);
    constructParamScalar(self->CalcVolumeMaskIntencity, kParamF32Vtable);
    constructParamScalar(self->BloomClampedLuminance, kParamF32Vtable);
    constructParamScalar(self->BloomThreshhold, kParamF32Vtable);
    constructParamScalar(self->BloomIntencity, kParamF32Vtable);
    constructParamScalar(self->IndoorFogRatio, kParamF32Vtable);
    constructParamScalar(self->IndoorFogStart, kParamF32Vtable);
    constructParamScalar(self->IndoorFogEnd, kParamF32Vtable);
    constructParamScalar(self->attenuationForGrd, kParamF32Vtable);
    auto* const obj = guestAddressOf(self->obj);
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, obj);
    obj->mVtable = gptr<const void>::from_raw(kParamObjVtable);
}

template <typename T>
void initPaletteScalar(agl::utl::Parameter<T>* param, T value, const char* name,
                       agl::utl::IParameterObj* obj, sead::SafeString& ss_name,
                       sead::SafeString& ss_label, bool construct_strings = true) {
    botw::GuestLocal<be<T>> val_local(value);
    sead::SafeString* name_ptr = &ss_name;
    sead::SafeString* label_ptr = &ss_label;
    if (construct_strings) {
        name_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, &ss_name,
                                                      botw::guest_rodata_cstr(name), 0u);
        label_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, &ss_label,
                                                       botw::guest_rodata_cstr(""), 0u);
    } else {
        ss_name = sead::SafeString(botw::guest_rodata_cstr(name));
        ss_label = sead::SafeString(botw::guest_rodata_cstr(""));
    }
    paramInitScalar<T>(param, val_local.ptr(), name_ptr, label_ptr, obj);
    botw::abi::call<void>(kDestroyTrivialObject, &ss_label, 2u);
    botw::abi::call<void>(kDestroyTrivialObject, &ss_name, 2u);
}

void initPaletteColor(agl::utl::Parameter<sead::Color4f>* param, f32 r, f32 g, f32 b, f32 a,
                      const char* name, agl::utl::IParameterObj* obj, sead::SafeString& ss_name,
                      sead::SafeString& ss_label) {
    botw::GuestLocal<sead::Color4f> color;
    auto* color_ptr = color4fCtor(color.ptr(), r, g, b, a);
    auto* name_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, &ss_name,
                                                        botw::guest_rodata_cstr(name), 0u);
    auto* label_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, &ss_label,
                                                         botw::guest_rodata_cstr(""), 0u);
    paramInitColor(param, color_ptr, name_ptr, label_ptr, obj);
    botw::abi::call<void>(kDestroyTrivialObject, &ss_label, 2u);
    botw::abi::call<void>(kDestroyTrivialObject, &ss_name, 2u);
}

void initCloudColor(EnvMgr::EnvPalette& pal, s32 cloud_idx, u32 field_offset, f32 r, f32 g, f32 b,
                    f32 a, const char* name, agl::utl::IParameterObj* obj,
                    sead::SafeString& ss_name, sead::SafeString& ss_label) {
    botw::GuestLocal<sead::Color4f> color;
    auto* color_ptr = color4fCtor(color.ptr(), r, g, b, a);
    auto* name_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, &ss_name,
                                                        botw::guest_rodata_cstr(name), 0u);
    auto* label_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, &ss_label,
                                                         botw::guest_rodata_cstr(""), 0u);
    auto* elem = botw::abi::call<u8*>(kSafeArrayAtCloud, &pal.cloud, cloud_idx);
    auto* param = reinterpret_cast<agl::utl::Parameter<sead::Color4f>*>(elem + field_offset);
    paramInitColor(param, color_ptr, name_ptr, label_ptr, obj);
    botw::abi::call<void>(kDestroyTrivialObject, &ss_label, 2u);
    botw::abi::call<void>(kDestroyTrivialObject, &ss_name, 2u);
}

void initCloudScalar(EnvMgr::EnvPalette& pal, s32 cloud_idx, u32 field_offset, f32 value,
                     const char* name, agl::utl::IParameterObj* obj, sead::SafeString& ss_name,
                     sead::SafeString& ss_label) {
    botw::GuestLocal<be<f32>> val_local(value);
    auto* name_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, &ss_name,
                                                        botw::guest_rodata_cstr(name), 0u);
    auto* label_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, &ss_label,
                                                         botw::guest_rodata_cstr(""), 0u);
    auto* elem = botw::abi::call<u8*>(kSafeArrayAtCloud, &pal.cloud, cloud_idx);
    auto* param = reinterpret_cast<agl::utl::Parameter<f32>*>(elem + field_offset);
    paramInitScalar<f32>(param, val_local.ptr(), name_ptr, label_ptr, obj);
    botw::abi::call<void>(kDestroyTrivialObject, &ss_label, 2u);
    botw::abi::call<void>(kDestroyTrivialObject, &ss_name, 2u);
}

void initBacklightPower(EnvMgr::EnvPalette& pal, s32 cloud_idx, f32 value, const char* name,
                        agl::utl::IParameterObj* obj) {
    botw::GuestLocal<be<f32>> val_local(value);
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
    auto* name_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, ss_name.ptr(),
                                                        botw::guest_rodata_cstr(name), 0u);
    auto* label_ptr = botw::abi::call<sead::SafeString*>(kConstructSafeString, ss_label.ptr(),
                                                         botw::guest_rodata_cstr(""), 0u);
    auto* param = botw::abi::call<agl::utl::Parameter<f32>*>(kSafeArrayAtBacklight,
                                                             &pal.Cloud0_BacklightPower, cloud_idx);
    paramInitScalar<f32>(param, val_local.ptr(), name_ptr, label_ptr, obj);
    botw::abi::call<void>(kDestroyTrivialObject, ss_label.ptr(), 2u);
    botw::abi::call<void>(kDestroyTrivialObject, ss_name.ptr(), 2u);
}
#endif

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
#if BOTW_GUEST_LAYOUT
    if (botw::host_to_guest(&pal) == 0u)
        return;
#endif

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
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
    initPaletteScalar(&pal.cloud.Cloud1_IntencityBase, 0.0f, "Cloud1_IntencityBase", obj, *ss_name,
                      *ss_label, false);
    initCloudColor(pal, 1, 0x2cu, 1.0f, 1.0f, 1.0f, 1.0f, "Cloud1_ColorHilight", obj, *ss_name,
                   *ss_label);
    initCloudScalar(pal, 1, 0x48u, 0.0f, "Cloud1_IntencityHilight", obj, *ss_name, *ss_label);
    initCloudColor(pal, 1, 0x58u, 1.0f, 1.0f, 1.0f, 1.0f, "Cloud1_ColorShadow", obj, *ss_name,
                   *ss_label);
    initCloudScalar(pal, 1, 0x74u, 0.0f, "Cloud1_IntencityShadow", obj, *ss_name, *ss_label);
    initCloudColor(pal, 1, 0x84u, 1.0f, 1.0f, 1.0f, 1.0f, "Cloud1_ColorBackLight", obj, *ss_name,
                   *ss_label);
    initBacklightPower(pal, 1, i < 8u ? 1.2f : 1.6f, "Cloud1_BacklightPower", obj);
    initCloudColor(pal, 2, 0x00u, 1.0f, 0.91f, 0.72f, 1.0f, "Cloud2_ColorBase", obj, *ss_name,
                   *ss_label);
    initCloudScalar(pal, 2, 0x1cu, 1.0f, "Cloud2_IntencityBase", obj, *ss_name, *ss_label);
    initCloudColor(pal, 2, 0x2cu, 1.0f, 0.91f, 0.72f, 1.0f, "Cloud2_ColorHilight", obj, *ss_name,
                   *ss_label);
    initCloudScalar(pal, 2, 0x48u, 48.0f, "Cloud2_IntencityHilight", obj, *ss_name, *ss_label);
    initCloudColor(pal, 2, 0x58u, 0.0f, 0.541f, 0.437f, 0.994f, "Cloud2_ColorShadow", obj, *ss_name,
                   *ss_label);
    initCloudScalar(pal, 2, 0x74u, 2.0f, "Cloud2_IntencityShadow", obj, *ss_name, *ss_label);
    initCloudColor(pal, 2, 0x84u, 0.0f, 0.0f, 0.0f, 0.0f, "Cloud2_ColorBackLight", obj, *ss_name,
                   *ss_label);
    initBacklightPower(pal, 2, i < 8u ? 1.2f : 1.6f, "Cloud2_BacklightPower", obj);
    initPaletteScalar(&pal.Cloud2NoUse, 1u, "Cloud2NoUse", obj, *ss_name, *ss_label);
    initPaletteScalar(&pal.CloudShadowOnOff, true, "CloudShadowOnOff", obj, *ss_name, *ss_label);
    initPaletteScalar(&pal.BloomOffsetStart, 19999.0f, "BloomOffsetStart", obj, *ss_name,
                      *ss_label);
    initPaletteScalar(&pal.BloomOffsetEnd, 20000.0f, "BloomOffsetEnd", obj, *ss_name, *ss_label);
    initPaletteScalar(&pal.BloomOffset, 2.0f, "BloomOffset", obj, *ss_name, *ss_label);
    initPaletteScalar(&pal.BloomClampedLuminance, 64.0f, "BloomClampedLuminance", obj, *ss_name,
                      *ss_label);
    initPaletteScalar(&pal.BloomThreshhold, 2.0f, "BloomThreshhold", obj, *ss_name, *ss_label);
    initPaletteScalar(&pal.BloomIntencity, 0.1f, "BloomIntencity", obj, *ss_name, *ss_label);
    initPaletteScalar(&pal.VolumeMaskColorNoUse, 1u, "VolumeMaskColorNoUse", obj, *ss_name,
                      *ss_label);
    initPaletteColor(&pal.VolumeMaskColor, 1.0f, 1.0f, 1.0f, 1.0f, "VolumeMaskColor", obj, *ss_name,
                     *ss_label);
    initPaletteScalar(&pal.VolumeMaskIntencity, 1.0f, "VolumeMaskIntencity", obj, *ss_name,
                      *ss_label);
    initPaletteScalar(&pal.AmbientIntencity, 1.0f, "AmbientIntencity", obj, *ss_name, *ss_label);
    initPaletteScalar(&pal.Exposure, 0.0f, "Exposure", obj, *ss_name, *ss_label);
#else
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
#endif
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

void EnvMgr::initDungeonFog() {
    if (worldInfoHasBeenLoaded())
        return;

    for (s32 i = 0; i < NumCdanAddFog; ++i) {
        CdanAddFog& entry = mCdanAddFog[i];
        auto* obj = &entry.obj;
#if BOTW_GUEST_LAYOUT
        {
            botw::GuestLocal<sead::SafeString> ss_name(
                sead::SafeString::fromGuestAddr(0x10300184u));
            botw::GuestLocal<sead::SafeString> ss_label(
                sead::SafeString::fromGuestAddr(0x10300180u));
            botw::GuestLocal<sead::SafeString> ss_meta(
                sead::SafeString::fromGuestAddr(0x102ff1d3u));
            entry.DungeonFogFogEnd.initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(),
                                                          ss_meta.ptr(), obj);
            entry.DungeonFogFogEnd.mValue = 300.0f;
        }
        {
            botw::GuestLocal<sead::SafeString> ss_name(
                sead::SafeString::fromGuestAddr(0x10300198u));
            botw::GuestLocal<sead::SafeString> ss_label(
                sead::SafeString::fromGuestAddr(0x10300180u));
            botw::GuestLocal<sead::SafeString> ss_meta(
                sead::SafeString::fromGuestAddr(0x102ff1d3u));
            entry.DungeonFogVolA.initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(),
                                                        ss_meta.ptr(), obj);
            entry.DungeonFogVolA.mValue = 10.0f;
        }
#else
        initParam(entry.DungeonFogFogEnd, 300.0f, "DungeonFogFogEnd", obj);
        initParam(entry.DungeonFogVolA, 10.0f, "DungeonFogVolA", obj);
#endif
    }
}

EnvMgr* EnvMgr::construct(EnvMgr* self) {
#if BOTW_GUEST_LAYOUT
    self = allocateIfNull(self);
    if (!self)
        return nullptr;

    botw::abi::call<void>(kWorldSubsystemBaseCtor, self);
    *guestAddressOf(self->mVtable08) = gptr<const void>::from_raw(kEnvMgrVtable08);
    *guestAddressOf(self->mVtable0c) = gptr<const void>::from_raw(kEnvMgrVtable0c);

    constructEnvPaletteStatic(self->mEnvPaletteStatic);
    constructTransition(self->mSkyEnvTimeDivision);
    constructTransition(self->mBloodMoonState);
    constructTransition(self->mPaletteSet);

    botw::abi::call<void>(kVecCtor, guestAddressOf(self->mEnvPalettes[0]),
                          static_cast<u32>(NumEnvPalettes), static_cast<u32>(sizeof(EnvPalette)),
                          kEnvPaletteElemCtor);
    botw::abi::call<void>(kVecCtor, guestAddressOf(self->mCdanAddFog[0]),
                          static_cast<u32>(NumCdanAddFog), static_cast<u32>(sizeof(CdanAddFog)),
                          kCdanAddFogElemCtor);
    constructEnvPaletteStatic(self->mEnvPaletteStaticUnused);
    botw::abi::call<void>(kVecCtor, guestAddressOf(self->mEnvAttributes[0]),
                          static_cast<u32>(NumEnvAttributes),
                          static_cast<u32>(sizeof(EnvAttribute)), kEnvAttributeElemCtor);
    botw::abi::call<void>(kVecCtor, guestAddressOf(self->mWeatherInfluences[0]),
                          static_cast<u32>(NumWeatherInfluences),
                          static_cast<u32>(sizeof(WeatherInfluence)), kWeatherInfluenceElemCtor);
    botw::abi::call<void>(kVecCtor, guestAddressOf(self->mRemains[0]), static_cast<u32>(NumRemains),
                          static_cast<u32>(sizeof(Remains)), kRemainsElemCtor);
    constructIndoorPalette(self->mIndoorPalette);

    for (auto& color : self->mUnkColors)
        constructDefaultColor4f(color);

    auto* const reset_self = botw::abi::call<EnvMgr*>(kInitBloodMoonDefaults, self);
    botw::abi::call<void>(kEnvMgrReset, reset_self);

    for (s32 i = 0; i < NumEnvAttributes; ++i)
        self->initEnvAttribute(i);
    for (s32 i = 0; i < NumEnvPalettes; ++i)
        self->initEnvPalette(i);
    for (s32 i = 0; i < NumWeatherInfluences; ++i)
        self->initWeatherInfluence(i);
    for (s32 i = 0; i < NumRemains; ++i)
        self->initRemains(i);
    self->initIndoorPalette();
    self->initEnvPaletteStatic();
    self->initDungeonFog();

    *guestAddressOf(self->mDungeonSizeType) = 1u;
    *guestAddressOf(self->mUnk3cebc) = 1.0f;
#else
    if (!self)
        return nullptr;
    auto initTransition = [](auto& field) {
        field.prev = 0;
        field.current = 0;
        field.progress = 0.0f;
    };
    initTransition(self->mSkyEnvTimeDivision);
    initTransition(self->mBloodMoonState);
    initTransition(self->mPaletteSet);
    for (s32 i = 0; i < NumEnvAttributes; ++i)
        self->initEnvAttribute(i);
    for (s32 i = 0; i < NumEnvPalettes; ++i)
        self->initEnvPalette(i);
    for (s32 i = 0; i < NumWeatherInfluences; ++i)
        self->initWeatherInfluence(i);
    for (s32 i = 0; i < NumRemains; ++i)
        self->initRemains(i);
    self->initIndoorPalette();
    self->initEnvPaletteStatic();
    self->initDungeonFog();
    self->mDungeonSizeType = 1u;
    self->mUnk3cebc = 1.0f;
#endif
    return self;
}

BOTW_EXPORT(0x0363d3f4, &EnvMgr::initEnvAttribute);
BOTW_EXPORT(0x0363d76c, &EnvMgr::initEnvPalette);
BOTW_EXPORT(0x0363ef20, &EnvMgr::initWeatherInfluence);
BOTW_EXPORT(0x0363f270, &EnvMgr::initRemains);
BOTW_EXPORT(0x0363f6b4, &EnvMgr::initIndoorPalette);
BOTW_EXPORT(0x0363f9dc, &EnvMgr::initEnvPaletteStatic);
BOTW_EXPORT(0x0363ff58, &EnvMgr::construct);
BOTW_EXPORT(0x0364cbb8, &color4fCtor);
BOTW_EXPORT(0x0364cc6c, &paramInitScalar<bool>);
BOTW_EXPORT(0x0364cd58, &paramInitScalar<u32>);
BOTW_EXPORT(0x0364cdec, &paramInitScalar<f32>);
BOTW_EXPORT(0x0364ce9c, &paramInitColor);

} // namespace ksys::world
