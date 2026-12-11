// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::action {

// Event environment actions write into world sub-manager 6 (fog/palette state).
struct WorldEnvSubMgrView {
    BOTW_PAD(0x00, 0x3ce5c);
    be<f32> mPaletteSpeed{};
    be<f32> mYfogRatio{};
    BOTW_PAD(0x3ce64, 0x04);
    be<f32> mDiffuseAttenuate{};
    BOTW_PAD(0x3ce6c, 0x70);
    be<s32> mYfogMode{};
    be<s32> mDiffuseAttenuateMode{};
    BOTW_PAD(0x3cee4, 0x20);
    be<s32> mPaletteType{};
    be<s32> mPaletteMode{};
    BOTW_PAD(0x3cf0c, 0x08);
    be<s32> mPaletteChangeFrame{};
    be<s32> mPaletteEndFrame{};
    BOTW_PAD(0x3cf1c, 0x01);
    be<u8> mPaletteDirty{};
};
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mPaletteSpeed, 0x3ce5c);
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mYfogRatio, 0x3ce60);
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mDiffuseAttenuate, 0x3ce68);
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mYfogMode, 0x3cedc);
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mDiffuseAttenuateMode, 0x3cee0);
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mPaletteType, 0x3cf04);
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mPaletteMode, 0x3cf08);
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mPaletteChangeFrame, 0x3cf14);
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mPaletteEndFrame, 0x3cf18);
BOTW_CHECK_OFFSET(WorldEnvSubMgrView, mPaletteDirty, 0x3cf1d);

// World sub-manager 3 (rain).
struct WorldRainSubMgrView {
    BOTW_PAD(0x00, 0x304);
    be<s32> mSplashRatio{};
    BOTW_PAD(0x308, 0x68);
    be<s32> mSplashMode{};
};
BOTW_CHECK_OFFSET(WorldRainSubMgrView, mSplashRatio, 0x304);
BOTW_CHECK_OFFSET(WorldRainSubMgrView, mSplashMode, 0x370);

struct EventColorScale {
    be<f32> r{};
    be<f32> g{};
    be<f32> b{};
    be<f32> scale{};
};
BOTW_CHECK_SIZE(EventColorScale, 0x10);

inline f32 quietF32(f32 v) { return static_cast<f32>(static_cast<f64>(v)); }

} // namespace uking::action
