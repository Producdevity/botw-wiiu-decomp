// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "utility/aglParameter.h"

namespace ksys::world {

class SkyMgr {
  public:
    static constexpr u32 kParamBoolVtable = 0x10300ac0u;
    static constexpr u32 kParamS32Vtable = 0x10300b50u;
    static constexpr u32 kParamF32Vtable = 0x10300be0u;
    static constexpr u32 kParamObjVtable = 0x10300c70u;

    struct PrCloud {
        void constructInPlace();

        agl::utl::Parameter<f32> mScrollSpd;
        agl::utl::Parameter<f32> mNoiseAdd1;
        agl::utl::Parameter<f32> mNoiseAdd2;
        agl::utl::Parameter<f32> mNoiseAdd1_side;
        agl::utl::Parameter<f32> mNoiseAdd2_side;
        agl::utl::Parameter<f32> mPosDensityChgRange;
        agl::utl::Parameter<f32> mPosDensityChgPower;
        agl::utl::Parameter<f32> mPosDensityChgSpeed;
        be<u32> mUnknown80;
        be<u8> mUnknown84;
        BOTW_PAD(0x85, 3);
        agl::utl::Parameter<f32> mWindVecAdd;
        be<f32> mUnknown98;
        agl::utl::Parameter<s32> mBaseTextureNo;
        agl::utl::Parameter<s32> mNoiseTextureNo;
        agl::utl::Parameter<bool> mbCloudTexBlend;
        agl::utl::Parameter<f32> mCloudTexBlendRate;
        agl::utl::Parameter<s32> mBaseTextureNo_Blend;
        agl::utl::Parameter<s32> mNoiseTextureNo_Blend;
        agl::utl::IParameterObj mObj;
    };

    struct PrCloudV {
        void constructInPlace();

        agl::utl::Parameter<f32> mDistotion;
        agl::utl::Parameter<f32> mDensity;
        agl::utl::Parameter<f32> mAlphaMul;
        agl::utl::Parameter<f32> mAlphaThreshold;
        agl::utl::Parameter<f32> mBaseTexScale;
        agl::utl::Parameter<f32> mEmbossWidth;
        agl::utl::Parameter<f32> mEmbossDensity;
        agl::utl::Parameter<f32> mShadowPower;
        agl::utl::Parameter<f32> mHighlightPower;
        agl::utl::Parameter<f32> mHighlightRange;
        agl::utl::Parameter<f32> mHighlightAmbient;
        agl::utl::Parameter<f32> mSkyHeight;
        agl::utl::Parameter<f32> mDensityMax;
        agl::utl::Parameter<f32> mDensityMin;
        agl::utl::Parameter<f32> mDensitySinSeedAdd;
        be<f32> mDensitySinSeed;
        be<bool> mDensitySinFlag;
        BOTW_PAD(0xf5, 3);
        agl::utl::Parameter<f32> mAlphaMulMax;
        agl::utl::Parameter<f32> mAlphaMulMin;
        agl::utl::Parameter<f32> mAlphaMulSinSeedAdd;
        be<f32> mAlphaMulSinSeed;
        be<bool> mAlphaMulSinFlag;
        BOTW_PAD(0x12d, 3);
        agl::utl::Parameter<f32> mDistotionMax;
        agl::utl::Parameter<f32> mDistotionMin;
        agl::utl::Parameter<f32> mDistotionSinSeedAdd;
        be<f32> mDistotionSinSeed;
        be<bool> mDistotionSinFlag;
        BOTW_PAD(0x165, 3);
        agl::utl::Parameter<f32> mAlphaThresholdMax;
        agl::utl::Parameter<f32> mAlphaThresholdMin;
        agl::utl::Parameter<f32> mAlphaThresholdSinSeedAdd;
        be<f32> mAlphaThresholdSinSeed;
        be<bool> mAlphaThresholdSinFlag;
        BOTW_PAD(0x19d, 3);
        agl::utl::Parameter<f32> mSkyHeightMax;
        agl::utl::Parameter<f32> mSkyHeightMin;
        agl::utl::Parameter<f32> mSkyHeightSinSeedAdd;
        be<f32> mSkyHeightSinSeed;
        be<bool> mSkyHeightSinFlag;
        BOTW_PAD(0x1d5, 3);
        agl::utl::Parameter<f32> mBaseTexScaleMax;
        agl::utl::Parameter<f32> mBaseTexScaleMin;
        agl::utl::Parameter<f32> mBaseTexScaleSinSeedAdd;
        be<f32> mBaseTexScaleSinSeed;
        be<bool> mBaseTexScaleSinFlag;
        BOTW_PAD(0x20d, 3);
        agl::utl::Parameter<f32> mBacklightPowe;
        agl::utl::Parameter<f32> mBacklightRange;
        agl::utl::Parameter<f32> mBacklightParam0;
        agl::utl::Parameter<f32> mBacklightParam1;
        agl::utl::Parameter<f32> mDarkSideNoiseParam;
        agl::utl::Parameter<f32> mLightSideNoiseParam;
        agl::utl::IParameterObj mObj;
    };

    struct SkyPalette {
        void constructInPlace();

        agl::utl::Parameter<f32> mPosDensityChgPower;
        agl::utl::Parameter<f32> mHeight;
        agl::utl::Parameter<f32> mDistotion;
        agl::utl::Parameter<f32> mDensity;
        agl::utl::Parameter<f32> mAlphaMul;
        agl::utl::Parameter<f32> mAlphaThreshold;
        agl::utl::Parameter<f32> mBaseTexScale;
        agl::utl::Parameter<f32> mSkyTexBlendRatio;
        agl::utl::IParameterObj mObj;
    };

    static constexpr s32 NumSkyPalettes = 8;

    struct CloudPat {
        void constructInPlace();

        agl::utl::Parameter<f32> mHeight;
        agl::utl::Parameter<f32> mDistotion;
        agl::utl::Parameter<f32> mDensity;
        agl::utl::Parameter<f32> mAlphaMul;
        agl::utl::Parameter<f32> mAlphaThreshold;
        agl::utl::Parameter<f32> mTexBlendRatio;
        agl::utl::IParameterObj mObj;
    };

    static constexpr s32 NumCloudPats = 3;

    struct CloudSpd {
        void constructInPlace();

        agl::utl::Parameter<f32> mCloudPatNoisePow;
        agl::utl::Parameter<f32> mCloudPatWindPow;
        agl::utl::IParameterObj mObj;
    };
};

BOTW_CHECK_SIZE(SkyMgr::PrCloud, 0x118);
BOTW_CHECK_SIZE(SkyMgr::PrCloudV, 0x28c);
BOTW_CHECK_SIZE(SkyMgr::SkyPalette, 0x9c);
BOTW_CHECK_SIZE(SkyMgr::CloudPat, 0x7c);
BOTW_CHECK_SIZE(SkyMgr::CloudSpd, 0x3c);

} // namespace ksys::world
