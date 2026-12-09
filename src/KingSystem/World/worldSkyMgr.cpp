// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/World/worldSkyMgr.h"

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

} // namespace ksys::world
