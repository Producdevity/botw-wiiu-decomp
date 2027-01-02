// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "gfx/seadColor.h"
#include "utility/aglParameter.h"

namespace ksys::world {

class EnvMgr {
  public:
    static constexpr s32 NumEnvPalettes = 207;
    static constexpr s32 NumCdanAddFog = 4;
    static constexpr s32 NumEnvAttributes = 59;
    static constexpr s32 NumWeatherInfluences = 4;
    static constexpr s32 NumRemains = 7;

    struct EnvPaletteStatic {
        agl::utl::Parameter<f32> rayleigh_baseHeigh;
        agl::utl::Parameter<f32> mie_baseHeight;
        agl::utl::Parameter<f32> mie_scatteringCoeff;
        agl::utl::Parameter<f32> mie_symmetricalPropert;
        agl::utl::Parameter<f32> YFogEnd;
        agl::utl::Parameter<f32> SfParam_far;
        agl::utl::Parameter<f32> SfParam_density;
        agl::utl::Parameter<u32> BloomComposeColorNoUse_8_8;
        agl::utl::Parameter<u32> BloomLayerColorNoUse_16_16;
        agl::utl::Parameter<u32> BloomLayerColorNoUse_32_32;
        agl::utl::Parameter<u32> BloomLayerColorNoUse_64_64;
        agl::utl::Parameter<sead::Color4f> BloomLayerColor_8_8;
        agl::utl::Parameter<sead::Color4f> BloomLayerColor_16_16;
        agl::utl::Parameter<sead::Color4f> BloomLayerColor_32_32;
        agl::utl::Parameter<sead::Color4f> BloomLayerColor_64_64;
        agl::utl::Parameter<u32> _200;
        agl::utl::Parameter<sead::Color4f> BloomComposeColor;
        agl::utl::IParameterObj obj;
    };

    struct EnvPalette {
        struct Cloud {
            agl::utl::Parameter<sead::Color4f> Cloud0_ColorBase;
            agl::utl::Parameter<f32> Cloud0_IntencityBase;
            agl::utl::Parameter<sead::Color4f> Cloud0_ColorHilight;
            agl::utl::Parameter<f32> Cloud0_IntencityHilight;
            agl::utl::Parameter<sead::Color4f> Cloud0_ColorShadow;
            agl::utl::Parameter<f32> Cloud0_IntencityShadow;
            agl::utl::Parameter<sead::Color4f> Cloud0_ColorBackLight;
            agl::utl::Parameter<sead::Color4f> Cloud1_ColorBase;
            agl::utl::Parameter<f32> Cloud1_IntencityBase;
            agl::utl::Parameter<sead::Color4f> Cloud1_ColorHilight;
            agl::utl::Parameter<f32> Cloud1_IntencityHilight;
            agl::utl::Parameter<sead::Color4f> Cloud1_ColorShadow;
            agl::utl::Parameter<f32> Cloud1_IntencityShadow;
            agl::utl::Parameter<sead::Color4f> Cloud1_ColorBackLight;
            agl::utl::Parameter<sead::Color4f> Cloud2_ColorBase;
            agl::utl::Parameter<f32> Cloud2_IntencityBase;
            agl::utl::Parameter<sead::Color4f> Cloud2_ColorHilight;
            agl::utl::Parameter<f32> Cloud2_IntencityHilight;
            agl::utl::Parameter<sead::Color4f> Cloud2_ColorShadow;
            agl::utl::Parameter<f32> Cloud2_IntencityShadow;
            agl::utl::Parameter<sead::Color4f> Cloud2_ColorBackLight;
        };

        agl::utl::Parameter<sead::Color4f> BgDifColor;
        agl::utl::Parameter<f32> BgDifIntencity;
        agl::utl::Parameter<sead::Color4f> FogColor;
        agl::utl::Parameter<f32> FogStart;
        agl::utl::Parameter<f32> FogEnd;
        agl::utl::Parameter<sead::Color4f> YFogColor;
        agl::utl::Parameter<f32> YFogStart;
        agl::utl::Parameter<u32> SkySunColorNoUse;
        agl::utl::Parameter<sead::Color4f> SkySunColor;
        agl::utl::Parameter<f32> SkyIsotropicfade;
        agl::utl::Parameter<f32> SfParam_near;
        agl::utl::Parameter<f32> SfParam_attenuation;
        agl::utl::Parameter<f32> SfParam_horizontal;
        agl::utl::Parameter<f32> afParam_attenuationForGrd;
        agl::utl::Parameter<f32> afParam_attenuationForSky;
        agl::utl::Parameter<f32> SkyRParam_rayleigh_amplifier;
        agl::utl::Parameter<f32> SkyRParam_mie_symmetricalProperty;
        agl::utl::Parameter<f32> SkyRParam_mie_amplifier;
        agl::utl::Parameter<f32> AmplifierForEnvMap;
        Cloud cloud;
        agl::utl::Parameter<u32> Cloud2NoUse;
        agl::utl::Parameter<bool> CloudShadowOnOff;
        agl::utl::Parameter<f32> BloomOffsetStart;
        agl::utl::Parameter<f32> BloomOffsetEnd;
        agl::utl::Parameter<f32> BloomOffset;
        agl::utl::Parameter<f32> BloomClampedLuminance;
        agl::utl::Parameter<f32> BloomThreshhold;
        agl::utl::Parameter<f32> BloomIntencity;
        agl::utl::Parameter<u32> VolumeMaskColorNoUse;
        agl::utl::Parameter<sead::Color4f> VolumeMaskColor;
        agl::utl::Parameter<f32> VolumeMaskIntencity;
        agl::utl::Parameter<f32> AmbientIntencity;
        agl::utl::Parameter<f32> Exposure;
        agl::utl::Parameter<f32> Cloud0_BacklightPower;
        agl::utl::Parameter<f32> Cloud1_BacklightPower;
        agl::utl::Parameter<f32> Cloud2_BacklightPower;
        agl::utl::IParameterObj obj;
    };

    struct CdanAddFog {
        agl::utl::Parameter<f32> DungeonFogFogEnd;
        agl::utl::Parameter<f32> DungeonFogVolA;
        agl::utl::IParameterObj obj;
    };

    struct EnvAttribute {
        agl::utl::Parameter<bool> DifUse;
        agl::utl::Parameter<f32> DifXang;
        agl::utl::Parameter<f32> DifYang;
        agl::utl::Parameter<s32> PaletteSel00;
        agl::utl::Parameter<s32> PaletteSel01;
        agl::utl::Parameter<s32> PaletteSel02;
        agl::utl::Parameter<s32> PaletteSel03;
        agl::utl::Parameter<s32> PaletteSel04;
        agl::utl::Parameter<s32> PaletteSel05;
        agl::utl::Parameter<s32> PaletteSel06;
        agl::utl::Parameter<s32> PaletteSel07;
        agl::utl::IParameterObj obj;
    };

    struct WeatherInfluence {
        agl::utl::Parameter<sead::Color4f> FeatureColor;
        agl::utl::Parameter<sead::Color4f> FeatureFogColor;
        agl::utl::Parameter<f32> CalcRayleigh;
        agl::utl::Parameter<f32> CalcMieSymmetrical;
        agl::utl::Parameter<f32> CalcMie;
        agl::utl::Parameter<f32> CalcVolumeMaskIntencity;
        agl::utl::Parameter<f32> BloomThreshhold;
        agl::utl::Parameter<f32> BloomIntencity;
        agl::utl::Parameter<f32> AddMoisture;
        agl::utl::IParameterObj obj;
    };

    struct Remains {
        agl::utl::Parameter<sead::Color4f> FeatureColor;
        agl::utl::Parameter<sead::Color4f> FeatureFogColor;
        agl::utl::Parameter<f32> AddFog_near;
        agl::utl::Parameter<f32> AddFog_far;
        agl::utl::Parameter<f32> AddFog_ratio;
        agl::utl::Parameter<f32> SfParam_near;
        agl::utl::Parameter<f32> SfParam_attenuation;
        agl::utl::Parameter<f32> CalcRayleigh;
        agl::utl::Parameter<f32> CalcMieSymmetrical;
        agl::utl::Parameter<f32> CalcMie;
        agl::utl::Parameter<f32> BloomThreshhold;
        agl::utl::Parameter<f32> BloomIntencity;
        agl::utl::Parameter<f32> CalcVolumeMaskIntencity;
        agl::utl::IParameterObj obj;
    };

    struct IndoorPalette {
        agl::utl::Parameter<sead::Color4f> FeatureColor;
        agl::utl::Parameter<f32> CalcVolumeMaskIntencity;
        agl::utl::Parameter<f32> BloomClampedLuminance;
        agl::utl::Parameter<f32> BloomThreshhold;
        agl::utl::Parameter<f32> BloomIntencity;
        agl::utl::Parameter<f32> IndoorFogRatio;
        agl::utl::Parameter<f32> IndoorFogStart;
        agl::utl::Parameter<f32> IndoorFogEnd;
        agl::utl::Parameter<f32> attenuationForGrd;
        agl::utl::IParameterObj obj;
    };

    struct TransitionU32 {
        be<u32> prev;
        be<u32> current;
        be<f32> progress;
    };

    struct TransitionS32 {
        be<s32> prev;
        be<s32> current;
        be<f32> progress;
    };

    static EnvMgr* construct(EnvMgr* self);

    void initEnvAttribute(s32 idx);
    void initEnvPalette(s32 idx);
    void initWeatherInfluence(s32 idx);
    void initRemains(s32 idx);
    void initIndoorPalette();
    void initEnvPaletteStatic();
    void initDungeonFog();

#if BOTW_GUEST_LAYOUT
    BOTW_PAD(0x00000, 0x00008);
    gptr<const void> mVtable08;
    gptr<const void> mVtable0c;
#else
    BOTW_PAD(0x00000, 0x00010);
#endif
    EnvPaletteStatic mEnvPaletteStatic;
    TransitionU32 mSkyEnvTimeDivision;
    TransitionU32 mBloodMoonState;
    TransitionS32 mPaletteSet;
    EnvPalette mEnvPalettes[NumEnvPalettes];
    CdanAddFog mCdanAddFog[NumCdanAddFog];
    EnvPaletteStatic mEnvPaletteStaticUnused;
    EnvAttribute mEnvAttributes[NumEnvAttributes];
    WeatherInfluence mWeatherInfluences[NumWeatherInfluences];
    Remains mRemains[NumRemains];
    IndoorPalette mIndoorPalette;
    sead::Color4f mUnkColors[6];
    BOTW_PAD(0x3ce54, 0x00068);
    be<f32> mUnk3cebc;
    BOTW_PAD(0x3cec0, 0x00050);
    u8 mDungeonSizeType;
    BOTW_PAD(0x3cf11, 0x0000f);
};

BOTW_CHECK_SIZE(EnvMgr::EnvPaletteStatic, 0x168);
BOTW_CHECK_SIZE(EnvMgr::EnvPalette, 0x468);
BOTW_CHECK_SIZE(EnvMgr::CdanAddFog, 0x3c);
BOTW_CHECK_SIZE(EnvMgr::EnvAttribute, 0xcc);
BOTW_CHECK_SIZE(EnvMgr::WeatherInfluence, 0xc4);
BOTW_CHECK_SIZE(EnvMgr::Remains, 0x104);
BOTW_CHECK_SIZE(EnvMgr::IndoorPalette, 0xb8);
BOTW_CHECK_SIZE(EnvMgr::TransitionU32, 0x0c);
BOTW_CHECK_SIZE(EnvMgr::TransitionS32, 0x0c);
BOTW_CHECK_SIZE(EnvMgr, 0x3cf20);

BOTW_CHECK_OFFSET(EnvMgr, mEnvPaletteStatic, 0x00010);
BOTW_CHECK_OFFSET(EnvMgr, mSkyEnvTimeDivision, 0x00178);
BOTW_CHECK_OFFSET(EnvMgr, mBloodMoonState, 0x00184);
BOTW_CHECK_OFFSET(EnvMgr, mPaletteSet, 0x00190);
BOTW_CHECK_OFFSET(EnvMgr, mEnvPalettes, 0x0019c);
BOTW_CHECK_OFFSET(EnvMgr, mCdanAddFog, 0x391b4);
BOTW_CHECK_OFFSET(EnvMgr, mEnvPaletteStaticUnused, 0x392a4);
BOTW_CHECK_OFFSET(EnvMgr, mEnvAttributes, 0x3940c);
BOTW_CHECK_OFFSET(EnvMgr, mWeatherInfluences, 0x3c310);
BOTW_CHECK_OFFSET(EnvMgr, mRemains, 0x3c620);
BOTW_CHECK_OFFSET(EnvMgr, mIndoorPalette, 0x3cd3c);
BOTW_CHECK_OFFSET(EnvMgr, mUnkColors, 0x3cdf4);
BOTW_CHECK_OFFSET(EnvMgr, mUnk3cebc, 0x3cebc);
BOTW_CHECK_OFFSET(EnvMgr, mDungeonSizeType, 0x3cf10);

} // namespace ksys::world
