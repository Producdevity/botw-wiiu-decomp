// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "math/seadVector.h"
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

    struct StructA {
        sead::Vector3f mVec0;
        sead::Vector3f mVecC;
        sead::Vector3f mVec18;
        sead::Vector3f mVec24;
        sead::Vector3f mVec30;
        sead::Vector3f mVec3C;
    };

    static SkyMgr* construct(SkyMgr* self);
    void reset();

    BOTW_PAD(0x00, 0x08);
    gptr<const void> mVtable;
    gptr<const void> mJobTag;
    StructA mStructA;
    be<u8> mBool58;
    be<u8> mBool59;
    BOTW_PAD(0x5a, 0x02);
    PrCloud mPrCloud[3];
    PrCloudV mPrCloudV[3][2];
    SkyPalette mSkyPalette0[NumSkyPalettes];
    SkyPalette mSkyPalette2[NumSkyPalettes];
    CloudPat mCloudPat0[NumCloudPats];
    CloudPat mCloudPat2[NumCloudPats];
    CloudSpd mCloudSpd[NumCloudPats];
    be<s32> mInt2048;
    be<f32> mFloat204c;
    agl::utl::Parameter<f32> mSunSlope;
    agl::utl::Parameter<f32> mSunMoonDispDist;
    agl::utl::Parameter<f32> mSunScale;
    agl::utl::Parameter<f32> mMoonScale;
    agl::utl::Parameter<f32> mSunDirYStop;
    agl::utl::IParameterObj mSunParamObj;
    sead::Vector3f mVec20bc[4];
    sead::Vector3f mSunDirInit;
    sead::Vector3f mSunAxis;
    sead::Vector2f mRandVec;
    sead::Vector2f mVec210c;
    be<f32> mFloat2114;
    be<f32> mFloat2118;
    be<f32> mFloat211c;
    be<f32> mFloat2120;
    be<f32> mFloat2124;
    be<f32> mFloat2128;
    be<f32> mFloat212c;
    be<f32> mFloat2130;
    be<f32> mFloat2134;
    be<f32> mFloat2138;
    be<f32> mFloat213c;
    be<f32> mFloat2140;
    be<f32> mFloat2144;
    be<f32> mFloat2148;
    be<f32> mFloat214c;
    be<f32> mFloat2150;
    be<f32> mFloat2154;
    be<f32> mFloat2158;
    be<f32> mFloat215c;
    be<f32> mFloat2160;
    be<f32> mFloat2164;
    be<f32> mFloat2168;
    be<f32> mFloat216c;
    be<f32> mFloat2170;
    be<f32> mFloat2174;
    be<f32> mFloat2178;
    be<s32> mInt217c;
    be<s32> mInt2180;
    be<s32> mInt2184;
    be<s32> mInt2188;
    be<s32> mInt218c;
    be<u8> mBool2190;
    be<u8> mBool2191;
    be<u8> mBool2192;
    be<u8> mBool2193;
    be<u8> mBool2194;
    be<u8> mBool2195;
    BOTW_PAD(0x2196, 0x02);
};

BOTW_CHECK_SIZE(SkyMgr::PrCloud, 0x118);
BOTW_CHECK_SIZE(SkyMgr::PrCloudV, 0x28c);
BOTW_CHECK_SIZE(SkyMgr::SkyPalette, 0x9c);
BOTW_CHECK_SIZE(SkyMgr::CloudPat, 0x7c);
BOTW_CHECK_SIZE(SkyMgr::CloudSpd, 0x3c);
BOTW_CHECK_SIZE(SkyMgr, 0x2198);
BOTW_CHECK_OFFSET(SkyMgr, mStructA, 0x10);
BOTW_CHECK_OFFSET(SkyMgr, mPrCloud, 0x5c);
BOTW_CHECK_OFFSET(SkyMgr, mPrCloudV, 0x3a4);
BOTW_CHECK_OFFSET(SkyMgr, mSkyPalette0, 0x12ec);
BOTW_CHECK_OFFSET(SkyMgr, mSkyPalette2, 0x17cc);
BOTW_CHECK_OFFSET(SkyMgr, mCloudPat0, 0x1cac);
BOTW_CHECK_OFFSET(SkyMgr, mCloudPat2, 0x1e20);
BOTW_CHECK_OFFSET(SkyMgr, mCloudSpd, 0x1f94);
BOTW_CHECK_OFFSET(SkyMgr, mSunSlope, 0x2050);
BOTW_CHECK_OFFSET(SkyMgr, mSunParamObj, 0x20a0);
BOTW_CHECK_OFFSET(SkyMgr, mSunDirInit, 0x20ec);
BOTW_CHECK_OFFSET(SkyMgr, mSunAxis, 0x20f8);
BOTW_CHECK_OFFSET(SkyMgr, mRandVec, 0x2104);
BOTW_CHECK_OFFSET(SkyMgr, mFloat2120, 0x2120);
BOTW_CHECK_OFFSET(SkyMgr, mFloat2130, 0x2130);

} // namespace ksys::world
