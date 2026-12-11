// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/World/worldSkyMgr.h"

#include <bit>
#include <cstring>

namespace ksys::world {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kVecCtor = 0x0420cbd8u;
static constexpr u32 kPrCloudVCtor = 0x0365c2b0u;
#endif

inline void constructParamObj(agl::utl::IParameterObj& obj) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &obj);
    obj.mVtable = gptr<const void>::from_raw(SkyMgr::kParamObjVtable);
#else
    (void)obj;
#endif
}

template <typename T> T* constructSubStruct(T* self) {
    if (!self) {
        self = botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    self->constructInPlace();
    return self;
}

[[maybe_unused]] SkyMgr::PrCloudV* constructPrCloudVRow(SkyMgr::PrCloudV* self) {
    if (!self) {
        self = botw::abi::call<SkyMgr::PrCloudV*>(agl::utl::kOperatorNew,
                                                  static_cast<u32>(sizeof(SkyMgr::PrCloudV) * 2));
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kVecCtor, self, 2u, static_cast<u32>(sizeof(SkyMgr::PrCloudV)),
                          kPrCloudVCtor);
#endif
    return self;
}

template <typename T>
void initSkyScalarParam(agl::utl::Parameter<T>* self, const be<T>* value,
                        const sead::SafeString* name, const sead::SafeString* label,
                        agl::utl::IParameterObj* obj) {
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

} // namespace

void SkyMgr::PrCloud::constructInPlace() {
    mScrollSpd.constructBase(kParamF32Vtable);
    mNoiseAdd1.constructBase(kParamF32Vtable);
    mNoiseAdd2.constructBase(kParamF32Vtable);
    mNoiseAdd1_side.constructBase(kParamF32Vtable);
    mNoiseAdd2_side.constructBase(kParamF32Vtable);
    mPosDensityChgRange.constructBase(kParamF32Vtable);
    mPosDensityChgPower.constructBase(kParamF32Vtable);
    mPosDensityChgSpeed.constructBase(kParamF32Vtable);
    mWindVecAdd.constructBase(kParamF32Vtable);
    mBaseTextureNo.constructBase(kParamS32Vtable);
    mNoiseTextureNo.constructBase(kParamS32Vtable);
    mbCloudTexBlend.constructBase(kParamBoolVtable);
    mCloudTexBlendRate.constructBase(kParamF32Vtable);
    mBaseTextureNo_Blend.constructBase(kParamS32Vtable);
    mNoiseTextureNo_Blend.constructBase(kParamS32Vtable);
    constructParamObj(mObj);
}

void SkyMgr::PrCloudV::constructInPlace() {
    mDistotion.constructBase(kParamF32Vtable);
    mDensity.constructBase(kParamF32Vtable);
    mAlphaMul.constructBase(kParamF32Vtable);
    mAlphaThreshold.constructBase(kParamF32Vtable);
    mBaseTexScale.constructBase(kParamF32Vtable);
    mEmbossWidth.constructBase(kParamF32Vtable);
    mEmbossDensity.constructBase(kParamF32Vtable);
    mShadowPower.constructBase(kParamF32Vtable);
    mHighlightPower.constructBase(kParamF32Vtable);
    mHighlightRange.constructBase(kParamF32Vtable);
    mHighlightAmbient.constructBase(kParamF32Vtable);
    mSkyHeight.constructBase(kParamF32Vtable);
    mDensityMax.constructBase(kParamF32Vtable);
    mDensityMin.constructBase(kParamF32Vtable);
    mDensitySinSeedAdd.constructBase(kParamF32Vtable);
    mAlphaMulMax.constructBase(kParamF32Vtable);
    mAlphaMulMin.constructBase(kParamF32Vtable);
    mAlphaMulSinSeedAdd.constructBase(kParamF32Vtable);
    mDistotionMax.constructBase(kParamF32Vtable);
    mDistotionMin.constructBase(kParamF32Vtable);
    mDistotionSinSeedAdd.constructBase(kParamF32Vtable);
    mAlphaThresholdMax.constructBase(kParamF32Vtable);
    mAlphaThresholdMin.constructBase(kParamF32Vtable);
    mAlphaThresholdSinSeedAdd.constructBase(kParamF32Vtable);
    mSkyHeightMax.constructBase(kParamF32Vtable);
    mSkyHeightMin.constructBase(kParamF32Vtable);
    mSkyHeightSinSeedAdd.constructBase(kParamF32Vtable);
    mBaseTexScaleMax.constructBase(kParamF32Vtable);
    mBaseTexScaleMin.constructBase(kParamF32Vtable);
    mBaseTexScaleSinSeedAdd.constructBase(kParamF32Vtable);
    mBacklightPowe.constructBase(kParamF32Vtable);
    mBacklightRange.constructBase(kParamF32Vtable);
    mBacklightParam0.constructBase(kParamF32Vtable);
    mBacklightParam1.constructBase(kParamF32Vtable);
    mDarkSideNoiseParam.constructBase(kParamF32Vtable);
    mLightSideNoiseParam.constructBase(kParamF32Vtable);
    constructParamObj(mObj);
}

void SkyMgr::SkyPalette::constructInPlace() {
    mPosDensityChgPower.constructBase(kParamF32Vtable);
    mHeight.constructBase(kParamF32Vtable);
    mDistotion.constructBase(kParamF32Vtable);
    mDensity.constructBase(kParamF32Vtable);
    mAlphaMul.constructBase(kParamF32Vtable);
    mAlphaThreshold.constructBase(kParamF32Vtable);
    mBaseTexScale.constructBase(kParamF32Vtable);
    mSkyTexBlendRatio.constructBase(kParamF32Vtable);
    constructParamObj(mObj);
}

void SkyMgr::CloudPat::constructInPlace() {
    mHeight.constructBase(kParamF32Vtable);
    mDistotion.constructBase(kParamF32Vtable);
    mDensity.constructBase(kParamF32Vtable);
    mAlphaMul.constructBase(kParamF32Vtable);
    mAlphaThreshold.constructBase(kParamF32Vtable);
    mTexBlendRatio.constructBase(kParamF32Vtable);
    constructParamObj(mObj);
}

void SkyMgr::CloudSpd::constructInPlace() {
    mCloudPatNoisePow.constructBase(kParamF32Vtable);
    mCloudPatWindPow.constructBase(kParamF32Vtable);
    constructParamObj(mObj);
}

BOTW_EXPORT(0x0365bdc4, &initSkyScalarParam<bool>);
BOTW_EXPORT(0x0365be6c, &initSkyScalarParam<s32>);
BOTW_EXPORT(0x0365bf08, &initSkyScalarParam<f32>);
BOTW_EXPORT(0x0365c82c, &constructPrCloudVRow);
BOTW_EXPORT(0x0365cb54, &constructSubStruct<SkyMgr::CloudSpd>);

namespace {

template <typename T>
void initSkyParam(agl::utl::Parameter<T>& param, T value, const char* name,
                  agl::utl::IParameterObj* obj) {
    botw::GuestLocal<be<T>> val_local(value);
    botw::GuestLocal<sead::SafeString> name_local(botw::guest_rodata_cstr(name));
    botw::GuestLocal<sead::SafeString> label_local(botw::guest_rodata_cstr(""));
    initSkyScalarParam<T>(&param, val_local.ptr(), name_local.ptr(), label_local.ptr(), obj);
}

struct PrCloudVDefaults {
    f32 distotion;
    f32 density;
    f32 density_max;
    f32 density_min;
    f32 density_sin_add;
    f32 alpha_mul;
    f32 alpha_threshold;
    f32 emboss_width;
    f32 emboss_density;
    f32 shadow_power;
    f32 highlight_power;
    f32 highlight_range;
    f32 highlight_ambient;
    f32 sky_height;
    f32 dark_side_noise;
    f32 light_side_noise;
};

[[maybe_unused]] void initPrCloudV(SkyMgr::PrCloudV& p, const PrCloudVDefaults& d) {
    auto* obj = &p.mObj;
    initSkyParam(p.mDistotion, d.distotion, "Distotion", obj);
    initSkyParam(p.mDistotionMax, d.distotion, "DistotionMax", obj);
    initSkyParam(p.mDistotionMin, d.distotion, "DistotionMin", obj);
    initSkyParam(p.mDistotionSinSeedAdd, 0.0f, "DistotionSinSeedAdd", obj);
    initSkyParam(p.mDensity, d.density, "Density", obj);
    initSkyParam(p.mDensityMax, d.density_max, "DensityMax", obj);
    initSkyParam(p.mDensityMin, d.density_min, "DensityMin", obj);
    initSkyParam(p.mDensitySinSeedAdd, d.density_sin_add, "DensitySinSeedAdd", obj);
    initSkyParam(p.mAlphaMul, d.alpha_mul, "AlphaMul", obj);
    initSkyParam(p.mAlphaMulMax, d.alpha_mul, "AlphaMulMax", obj);
    initSkyParam(p.mAlphaMulMin, d.alpha_mul, "AlphaMulMin", obj);
    initSkyParam(p.mAlphaMulSinSeedAdd, 0.0f, "AlphaMulSinSeedAdd", obj);
    initSkyParam(p.mAlphaThreshold, d.alpha_threshold, "AlphaThreshold", obj);
    initSkyParam(p.mAlphaThresholdMax, d.alpha_threshold, "AlphaThresholdMax", obj);
    initSkyParam(p.mAlphaThresholdMin, d.alpha_threshold, "AlphaThresholdMin", obj);
    initSkyParam(p.mAlphaThresholdSinSeedAdd, 0.0f, "AlphaThresholdSinSeedAdd", obj);
    initSkyParam(p.mBaseTexScale, 1.0f, "BaseTexScale", obj);
    initSkyParam(p.mBaseTexScaleMax, 1.0f, "BaseTexScaleMax", obj);
    initSkyParam(p.mBaseTexScaleMin, 1.0f, "BaseTexScaleMin", obj);
    initSkyParam(p.mBaseTexScaleSinSeedAdd, 0.0f, "BaseTexScaleSinSeedAdd", obj);
    initSkyParam(p.mEmbossWidth, d.emboss_width, "EmbossWidth", obj);
    initSkyParam(p.mEmbossDensity, d.emboss_density, "EmbossDensity", obj);
    initSkyParam(p.mShadowPower, d.shadow_power, "ShadowPower", obj);
    initSkyParam(p.mHighlightPower, d.highlight_power, "HighlightPower", obj);
    initSkyParam(p.mHighlightRange, d.highlight_range, "HighlightRange", obj);
    initSkyParam(p.mHighlightAmbient, d.highlight_ambient, "HighlightAmbient", obj);
    initSkyParam(p.mSkyHeight, d.sky_height, "SkyHeight", obj);
    initSkyParam(p.mSkyHeightMax, d.sky_height, "SkyHeightMax", obj);
    initSkyParam(p.mSkyHeightMin, d.sky_height, "SkyHeightMin", obj);
    initSkyParam(p.mSkyHeightSinSeedAdd, 0.0f, "SkyHeightSinSeedAdd", obj);
    initSkyParam(p.mBacklightPowe, 1.5f, "BacklightPowe", obj);
    initSkyParam(p.mBacklightRange, 0.65f, "BacklightRange", obj);
    initSkyParam(p.mBacklightParam0, 0.2f, "BacklightParam0", obj);
    initSkyParam(p.mBacklightParam1, 0.45f, "BacklightParam1", obj);
    initSkyParam(p.mDarkSideNoiseParam, d.dark_side_noise, "DarkSideNoiseParam", obj);
    initSkyParam(p.mLightSideNoiseParam, d.light_side_noise, "LightSideNoiseParam", obj);
}

#if BOTW_GUEST_LAYOUT
f32 nextGlobalRandomF32() {
    constexpr u32 kGlobalRandomInstance = 0x1046c948u;
    constexpr u32 kRandomGetU32 = 0x030c499cu;
    void* rng = botw::guest_to_host<gptr<void>>(kGlobalRandomInstance)->get();
    const u32 r = botw::abi::call<u32>(kRandomGetU32, rng);
    const u32 bits = (r >> 9) | 0x3f800000u;
    return std::bit_cast<f32>(bits) - 1.0f;
}
#endif

} // namespace

SkyMgr* SkyMgr::construct(SkyMgr* self) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kJobCtor = 0x03670ef0u;
    constexpr u32 kPrCloudCtor = 0x0365c010u;
    constexpr u32 kPrCloudVRowCtor = 0x0365c82cu;
    constexpr u32 kSkyPaletteCtor = 0x0365c884u;
    constexpr u32 kCloudPatCtor = 0x0365ca10u;
    constexpr u32 kCloudSpdCtor = 0x0365cb54u;
    constexpr u32 kCosf = 0x04210d48u;
    constexpr u32 kSinf = 0x04210514u;
    constexpr u32 kVec3Normalize = 0x0365bd4cu;
    constexpr u32 kReset = 0x0364f324u;

    if (!self) {
        self = botw::abi::call<SkyMgr*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(SkyMgr)));
        if (!self)
            return nullptr;
    }

    botw::abi::call<void>(kJobCtor, self);
    self->mVtable = gptr<const void>::from_raw(0x10301470u);
    self->mJobTag = gptr<const void>::from_raw(0x10301460u);

    botw::abi::call<void>(kVecCtor, self->mPrCloud, 3u, static_cast<u32>(sizeof(PrCloud)),
                          kPrCloudCtor);
    botw::abi::call<void>(kVecCtor, self->mPrCloudV, 3u, static_cast<u32>(sizeof(PrCloudV) * 2),
                          kPrCloudVRowCtor);
    botw::abi::call<void>(kVecCtor, self->mSkyPalette0, static_cast<u32>(NumSkyPalettes),
                          static_cast<u32>(sizeof(SkyPalette)), kSkyPaletteCtor);
    botw::abi::call<void>(kVecCtor, self->mSkyPalette2, static_cast<u32>(NumSkyPalettes),
                          static_cast<u32>(sizeof(SkyPalette)), kSkyPaletteCtor);
    botw::abi::call<void>(kVecCtor, self->mCloudPat0, static_cast<u32>(NumCloudPats),
                          static_cast<u32>(sizeof(CloudPat)), kCloudPatCtor);
    botw::abi::call<void>(kVecCtor, self->mCloudPat2, static_cast<u32>(NumCloudPats),
                          static_cast<u32>(sizeof(CloudPat)), kCloudPatCtor);
    botw::abi::call<void>(kVecCtor, self->mCloudSpd, static_cast<u32>(NumCloudPats),
                          static_cast<u32>(sizeof(CloudSpd)), kCloudSpdCtor);

    self->mSunSlope.constructBase(kParamF32Vtable);
    self->mSunMoonDispDist.constructBase(kParamF32Vtable);
    self->mSunScale.constructBase(kParamF32Vtable);
    self->mMoonScale.constructBase(kParamF32Vtable);
    self->mSunDirYStop.constructBase(kParamF32Vtable);
    constructParamObj(self->mSunParamObj);

    self->mStructA.mVec18 = {0.0f, 0.0f, 0.0f};
    self->mStructA.mVec24 = {0.0f, 0.0f, 0.0f};
    self->mSunDirInit.x = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dd4u));
    self->mSunDirInit.y = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dd8u));
    self->mSunDirInit.z = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300ddcu));
    self->mStructA.mVec0 = {0.0f, 0.0f, 0.0f};
    self->mStructA.mVecC = {0.0f, 0.0f, 0.0f};
    self->mRandVec.x = nextGlobalRandomF32();
    self->mRandVec.y = nextGlobalRandomF32();

    struct PrCloudDefaults {
        f32 scroll_spd;
        f32 noise_add1;
        f32 noise_add2;
        f32 wind_vec_add;
        s32 noise_tex_blend;
    };
    static constexpr PrCloudDefaults kCloudDefaults[3] = {
        {-0.35f, -0.75f, -0.2f, 0.262f, 4},
        {-0.5f, -0.25f, -0.5f, 0.0f, 4},
        {-0.5f, -0.25f, -0.5f, 0.0f, 3},
    };
    for (int i = 0; i < 3; ++i) {
        auto& c = self->mPrCloud[i];
        const auto& d = kCloudDefaults[i];
        initSkyParam(c.mScrollSpd, d.scroll_spd, "ScrollSpd", &c.mObj);
        initSkyParam(c.mNoiseAdd1, d.noise_add1, "NoiseAdd1", &c.mObj);
        initSkyParam(c.mNoiseAdd2, d.noise_add2, "NoiseAdd2", &c.mObj);
        initSkyParam(c.mNoiseAdd1_side, -0.2f, "NoiseAdd1_side", &c.mObj);
        initSkyParam(c.mNoiseAdd2_side, -0.3f, "NoiseAdd2_side", &c.mObj);
        initSkyParam(c.mPosDensityChgRange, 0.0f, "PosDensityChgRange", &c.mObj);
        initSkyParam(c.mPosDensityChgPower, 0.0f, "PosDensityChgPower", &c.mObj);
        initSkyParam(c.mPosDensityChgSpeed, 0.0f, "PosDensityChgSpeed", &c.mObj);
        initSkyParam(c.mWindVecAdd, d.wind_vec_add, "WindVecAdd", &c.mObj);
        initSkyParam(c.mBaseTextureNo, 2, "BaseTextureNo", &c.mObj);
        initSkyParam(c.mNoiseTextureNo, 3, "NoiseTextureNo", &c.mObj);
        initSkyParam(c.mbCloudTexBlend, false, "bCloudTexBlend", &c.mObj);
        initSkyParam(c.mCloudTexBlendRate, 0.0f, "CloudTexBlendRate", &c.mObj);
        initSkyParam(c.mBaseTextureNo_Blend, 4, "BaseTextureNo_Blend", &c.mObj);
        initSkyParam(c.mNoiseTextureNo_Blend, d.noise_tex_blend, "NoiseTextureNo_Blend", &c.mObj);
    }

    self->mPrCloud[0].mNoiseTextureNo_Blend.mValue = 3;
    self->mPrCloud[2].mNoiseTextureNo_Blend.mValue = 3;
    for (int i = 0; i < 3; ++i) {
        self->mPrCloud[i].mUnknown98 = 1.0f;
        self->mPrCloud[i].mUnknown84 = 0u;
        self->mPrCloud[i].mUnknown80 = 0u;
    }

    static constexpr PrCloudVDefaults kCloudVDefaults[3][2] = {
        {
            {0.6f, 0.3f, 0.3f, 0.3f, 0.0f, 0.4f, 0.7f, 1.0f, 1.0f, 0.249f, 1.0f, 0.8f, 0.1f,
             15000.0f, 1.0f, 0.25f},
            {0.6f, 0.65f, 0.65f, 0.65f, 0.0f, 0.65f, 0.95f, 0.06f, 0.039f, 0.223f, 1.0f, 0.8f, 0.1f,
             13000.0f, 0.5f, 1.0f},
        },
        {
            {0.6f, 0.2f, 0.05f, 0.05f, 0.01f, 0.4f, 0.7f, 1.0f, 1.0f, 0.249f, 1.0f, 0.8f, 0.1f,
             15000.0f, 1.0f, 0.25f},
            {1.0f, 0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.249f, 1.0f, 0.8f, 0.1f,
             15000.0f, 0.5f, 1.0f},
        },
        {
            {0.6f, 0.3f, 0.3f, 0.3f, 0.0f, 1.0f, 0.7f, 0.08904f, 0.5f, 0.75f, 20.0f, 1.7f, 0.5f,
             14500.0f, 1.0f, 0.25f},
            {0.6f, 0.65f, 0.65f, 0.65f, 0.0f, 1.0f, 0.8f, 0.08904f, 0.5f, 0.75f, 20.0f, 1.7f, 0.5f,
             10000.0f, 0.5f, 1.0f},
        },
    };
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 2; ++j)
            initPrCloudV(self->mPrCloudV[i][j], kCloudVDefaults[i][j]);
    }

    initSkyParam(self->mSunSlope, 1.1f, "SunSlope", &self->mSunParamObj);
    initSkyParam(self->mSunMoonDispDist, -24000.0f, "SunMoonDispDist", &self->mSunParamObj);
    initSkyParam(self->mSunScale, 2400.0f, "SunScale", &self->mSunParamObj);
    initSkyParam(self->mMoonScale, 2400.0f, "MoonScale", &self->mSunParamObj);
    initSkyParam(self->mSunDirYStop, -55000.0f, "SunDirYStop", &self->mSunParamObj);

    self->mFloat2120 = 0.0f;
    self->mFloat2124 = 0.0f;
    const f32 angle = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300e74u));
    const f32 c = botw::abi::call<f32>(kCosf, angle);
    const f32 s = botw::abi::call<f32>(kSinf, angle);
    self->mSunAxis.x = -(c * 0.0f);
    self->mSunAxis.y = -s;
    self->mSunAxis.z = -c;
    botw::abi::call<f32>(kVec3Normalize, &self->mSunAxis);

    self->mFloat2128 = 0.0f;
    self->mFloat212c = 0.0f;
    self->mFloat2130 = 0.2f;

    const f32 two_pi = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300e78u));
    const f32 a = nextGlobalRandomF32() * two_pi;
    const f32 b = nextGlobalRandomF32() * two_pi;
    const f32 r_c = nextGlobalRandomF32() * two_pi;
    const f32 d = nextGlobalRandomF32() * two_pi;
    const f32 e = nextGlobalRandomF32() * two_pi;
    const f32 f = nextGlobalRandomF32() * two_pi;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 2; ++j) {
            auto& pr = self->mPrCloudV[i][j];
            pr.mDensitySinSeed = a;
            pr.mAlphaMulSinSeed = b;
            pr.mDistotionSinSeed = r_c;
            pr.mAlphaThresholdSinSeed = d;
            pr.mSkyHeightSinSeed = e;
            pr.mBaseTexScaleSinSeed = f;
            pr.mDensitySinFlag = false;
            pr.mAlphaMulSinFlag = false;
            pr.mDistotionSinFlag = false;
            pr.mAlphaThresholdSinFlag = false;
            pr.mSkyHeightSinFlag = false;
            pr.mBaseTexScaleSinFlag = false;
        }
    }

    for (int i = 0; i < NumSkyPalettes; ++i) {
        auto& pal0 = self->mSkyPalette0[i];
        initSkyParam(pal0.mPosDensityChgPower, 0.0f, "Sky0PosDensityChgPower", &pal0.mObj);
        initSkyParam(pal0.mHeight, 15000.0f, "Sky0Height", &pal0.mObj);
        initSkyParam(pal0.mDistotion, 0.6f, "Sky0Distotion", &pal0.mObj);
        initSkyParam(pal0.mDensity, 0.65f, "Sky0Density", &pal0.mObj);
        initSkyParam(pal0.mAlphaMul, 0.65f, "Sky0AlphaMul", &pal0.mObj);
        initSkyParam(pal0.mAlphaThreshold, 0.95f, "Sky0AlphaThreshold", &pal0.mObj);
        initSkyParam(pal0.mBaseTexScale, 1.0f, "Sky0BaseTexScale", &pal0.mObj);
        initSkyParam(pal0.mSkyTexBlendRatio, 0.0f, "Sky0TexBlendRatio", &pal0.mObj);

        auto& pal2 = self->mSkyPalette2[i];
        initSkyParam(pal2.mPosDensityChgPower, 0.0f, "Sky2PosDensityChgPower", &pal2.mObj);
        initSkyParam(pal2.mHeight, 15000.0f, "Sky2Height", &pal2.mObj);
        initSkyParam(pal2.mDistotion, 0.6f, "Sky2Distotion", &pal2.mObj);
        initSkyParam(pal2.mDensity, 0.65f, "Sky2Density", &pal2.mObj);
        initSkyParam(pal2.mAlphaMul, 0.65f, "Sky2AlphaMul", &pal2.mObj);
        initSkyParam(pal2.mAlphaThreshold, 0.95f, "Sky2AlphaThreshold", &pal2.mObj);
        initSkyParam(pal2.mBaseTexScale, 1.0f, "Sky2BaseTexScale", &pal2.mObj);
        initSkyParam(pal2.mSkyTexBlendRatio, 0.0f, "Sky2TexBlendRatio", &pal2.mObj);
    }

    for (int i = 0; i < NumCloudPats; ++i) {
        auto& cp0 = self->mCloudPat0[i];
        initSkyParam(cp0.mHeight, 10000.0f, "0Height", &cp0.mObj);
        initSkyParam(cp0.mDistotion, 0.6f, "0Distotion", &cp0.mObj);
        initSkyParam(cp0.mDensity, 0.55f, "0Density", &cp0.mObj);
        initSkyParam(cp0.mAlphaMul, 0.9f, "0AlphaMul", &cp0.mObj);
        initSkyParam(cp0.mAlphaThreshold, 0.95f, "0AlphaThreshold", &cp0.mObj);
        initSkyParam(cp0.mTexBlendRatio, 0.75f, "0TexBlendRatio", &cp0.mObj);

        auto& cp2 = self->mCloudPat2[i];
        initSkyParam(cp2.mHeight, 5000.0f, "0Height", &cp2.mObj);
        initSkyParam(cp2.mDistotion, 0.6f, "0Distotion", &cp2.mObj);
        initSkyParam(cp2.mDensity, 0.5f, "0Density", &cp2.mObj);
        initSkyParam(cp2.mAlphaMul, 0.9f, "0AlphaMul", &cp2.mObj);
        initSkyParam(cp2.mAlphaThreshold, 0.925f, "0AlphaThreshold", &cp2.mObj);
        initSkyParam(cp2.mTexBlendRatio, 0.75f, "0TexBlendRatio", &cp2.mObj);

        auto& cs = self->mCloudSpd[i];
        initSkyParam(cs.mCloudPatNoisePow, 0.4f, "CLOUDPAT_noisePow", &cs.mObj);
        initSkyParam(cs.mCloudPatWindPow, 0.004f, "CLOUDPAT_windPow", &cs.mObj);
    }

    botw::abi::call<void>(kReset, self);
    return self;
#else
    return self;
#endif
}

void SkyMgr::reset() {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kWorldMgrInstance = 0x1047be88u;
    constexpr u32 kTimeMgrGetTime = 0x03661b00u;
    constexpr u32 kUnknownMgrInstance = 0x1046f428u;
    constexpr u32 kUnknownMgrSet = 0x0340a000u;

    auto* world_mgr = botw::guest_to_host<gptr<u8>>(kWorldMgrInstance)->get();
    void* time_mgr = nullptr;
    if (static_cast<u32>(*reinterpret_cast<const be<u32>*>(world_mgr + 0x45c)) != 0u) {
        auto* slot = reinterpret_cast<const gptr<gptr<void>>*>(world_mgr + 0x464)->get();
        time_mgr = slot->get();
    }
    const f32 time = botw::abi::call<f32>(kTimeMgrGetTime, time_mgr);

    const f32 one = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300db8u));
    const f32 zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dbcu));
    const f32 init_211c = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dc0u));
    const f32 init_2138 = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dc4u));

    mBool2192 = 0u;
    mBool59 = 0u;
    mFloat2134 = one;
    mBool58 = 0u;
    mFloat2114 = zero;
    mFloat2118 = zero;
    mFloat2138 = init_2138;
    mBool2190 = 0u;
    mFloat211c = init_211c;
    mBool2191 = 0u;
    mInt217c = 0;

    const s32 stage_type = static_cast<s32>(*reinterpret_cast<const be<s32>*>(world_mgr + 0x530));
    void* unk_mgr = botw::guest_to_host<gptr<void>>(kUnknownMgrInstance)->get();
    if (stage_type == 1 || stage_type == 4 || stage_type == 3) {
        const f32 lo = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dc8u));
        const f32 hi = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dccu));
        if (time < lo || time > hi) {
            botw::abi::call<void>(kUnknownMgrSet, unk_mgr, -1);
            mBool2190 = 1u;
        } else {
            botw::abi::call<void>(kUnknownMgrSet, unk_mgr, 0);
        }
    } else {
        botw::abi::call<void>(kUnknownMgrSet, unk_mgr, -1);
    }

    const f32 bias = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dd0u));
    for (int i = 0; i < 3; ++i) {
        const f32 r = nextGlobalRandomF32();
        mPrCloud[i].mUnknown98 = (r + r) + bias;
    }

    mSunDirInit.x = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dd4u));
    mSunDirInit.y = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300dd8u));
    mSunDirInit.z = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300ddcu));

    mFloat213c = bias;
    mFloat2140 = bias;
    mVec20bc[2] = {zero, one, zero};
    mVec20bc[3] = {zero, one, zero};
    mInt2180 = 0;
    mInt2184 = 0;

    mRandVec.x = nextGlobalRandomF32();
    mRandVec.y = nextGlobalRandomF32();
    mVec210c = {zero, zero};
    mInt2188 = 0;
    mInt218c = 0;

    mVec20bc[0] = {zero, one, zero};
    mVec20bc[1] = {one, zero, zero};
    mBool2193 = 0u;
    mBool2194 = 1u;
    mBool2195 = 0u;
    mFloat2144 = zero;
    mFloat2148 = zero;
    mFloat214c = one;
    mFloat2150 = one;
    mInt2048 = -1;
    mFloat204c = zero;

    const f32 c_de0 = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300de0u));
    const f32 c_de4 = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10300de4u));
    mFloat2154 = one;
    mFloat2158 = zero;
    mFloat215c = c_de0;
    mFloat2160 = c_de4;
    mFloat2164 = one;
    mFloat2168 = c_de4;
    mFloat216c = c_de4;
    mFloat2170 = one;
    mFloat2174 = zero;
    mFloat2178 = one;
#endif
}

BOTW_EXPORT(0x0364f324, &SkyMgr::reset);
BOTW_EXPORT(0x0364f620, &SkyMgr::construct);

} // namespace ksys::world
