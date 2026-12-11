// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

template <typename T, u32 GuardAddr, u32 TypeAddr, u32 VtableAddr>
inline T* dynamicCastActor(ksys::act::Actor* actor) {
    if (detail::readGlobal<u32>(GuardAddr) == 0) {
        detail::writeGlobal<u32>(GuardAddr, 1u);
        detail::writeGlobal<u32>(TypeAddr, VtableAddr);
    }
    if (!actor)
        return nullptr;
    if (detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr<void>(TypeAddr)) == 0)
        return nullptr;
    return reinterpret_cast<T*>(actor);
}

struct UiScreenMgrView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mCount{};
    gptr<gptr<void>> mScreens{};

    void* getScreen(u32 idx) const {
        auto* arr = detail::ptrOf(mScreens);
        return detail::ptrOf(static_cast<u32>(mCount) > idx ? arr[idx] : arr[0]);
    }
};
BOTW_CHECK_OFFSET(UiScreenMgrView, mCount, 0x14);
BOTW_CHECK_OFFSET(UiScreenMgrView, mScreens, 0x18);

template <typename T, u32 GuardAddr, u32 TypeAddr, u32 VtableAddr>
inline T* dynamicCastUiScreen(u32 idx) {
    auto* mgr = detail::readGlobalPtr<UiScreenMgrView>(0x1047e650u);
    void* screen = mgr->getScreen(idx);
    if (detail::readGlobal<u32>(GuardAddr) == 0) {
        detail::writeGlobal<u32>(GuardAddr, 1u);
        detail::writeGlobal<u32>(TypeAddr, VtableAddr);
    }
    if (!screen)
        return nullptr;
    if (detail::vcallAt<u32>(screen, 0x0c, 0x14, detail::globalPtr<void>(TypeAddr)) == 0)
        return nullptr;
    return reinterpret_cast<T*>(screen);
}

} // namespace uking::action
