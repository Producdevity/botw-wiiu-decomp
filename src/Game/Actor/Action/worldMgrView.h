// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

constexpr u32 kWorldMgrInstanceAddr = 0x1047be88u;

struct WorldMgrView {
    BOTW_PAD(0x00, 0x45c);
    be<u32> mSubMgrCount{};
    BOTW_PAD(0x460, 0x04);
    gptr<gptr<void>> mSubMgrs{};

    template <typename T = void> T* getSubMgr(u32 idx) const {
        if (static_cast<u32>(mSubMgrCount) <= idx)
            return nullptr;
        auto* list = detail::ptrOf(mSubMgrs);
        return reinterpret_cast<T*>(detail::ptrOf(list[idx]));
    }
};
BOTW_CHECK_OFFSET(WorldMgrView, mSubMgrCount, 0x45c);
BOTW_CHECK_OFFSET(WorldMgrView, mSubMgrs, 0x464);

struct WorldSkySubMgrView {
    BOTW_PAD(0x00, 0x12a);
    be<u8> mBloodyMoonEnv{};
    BOTW_PAD(0x12b, 0x01);
    be<u8> mMoonType{};
};
BOTW_CHECK_OFFSET(WorldSkySubMgrView, mBloodyMoonEnv, 0x12a);
BOTW_CHECK_OFFSET(WorldSkySubMgrView, mMoonType, 0x12c);

struct WorldCloudSubMgrView {
    BOTW_PAD(0x00, 0x2180);
    be<u32> mCloudShadowFlag{};
    BOTW_PAD(0x2184, 0x04);
    be<s32> mSkyPaletteType{};
    be<s32> mSkyPaletteMode{};
};
BOTW_CHECK_OFFSET(WorldCloudSubMgrView, mCloudShadowFlag, 0x2180);
BOTW_CHECK_OFFSET(WorldCloudSubMgrView, mSkyPaletteType, 0x2188);
BOTW_CHECK_OFFSET(WorldCloudSubMgrView, mSkyPaletteMode, 0x218c);

inline WorldMgrView* getWorldMgr() {
    return detail::readGlobalPtr<WorldMgrView>(kWorldMgrInstanceAddr);
}

} // namespace uking::action
