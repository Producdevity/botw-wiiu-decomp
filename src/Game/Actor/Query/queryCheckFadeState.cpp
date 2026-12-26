// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckFadeState.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::query {

namespace detail = uking::action::detail;

namespace {

enum FadeType : u32 { FadeType_Screen = 0, FadeType_Demo = 1 };
enum FadeState : u32 {
    FadeState_FadedOut = 0,
    FadeState_FadingOut = 1,
    FadeState_FadedIn = 2,
    FadeState_FadingIn = 3,
};

/// Screen with the index, if it is a fade screen.
template <u32 TypeGuard, u32 TypeInfo>
void* getFadeScreen(const action::UiScreenMgrView& mgr, u32 index) {
    constexpr u32 kTypeVtable = 0x1018f200u;
    auto* screen = mgr.getScreen(index);
    if (detail::readGlobal<u32>(TypeGuard) == 0u) {
        detail::writeGlobal<u32>(TypeInfo, kTypeVtable);
        detail::writeGlobal<u32>(TypeGuard, 1u);
    }
    if (screen == nullptr ||
        detail::vcallAt<u32>(screen, 0x0c, 0x14, detail::globalPtr(TypeInfo)) == 0u) {
        return nullptr;
    }
    return screen;
}

template <u32 Function> bool checkScreen(void* screen) {
    return botw::abi::call<u32>(Function, screen) != 0u;
}

bool isInFadeState(void* screen, u32 state) {
    constexpr u32 kIsFadedOut = 0x03a3e880u;
    constexpr u32 kIsFadingOut = 0x03a3e8acu;
    constexpr u32 kIsFadedIn = 0x03a3e4dcu;
    constexpr u32 kIsFadingIn = 0x03a3e8e8u;
    switch (state) {
    case FadeState_FadedOut:
        return checkScreen<kIsFadedOut>(screen);
    case FadeState_FadingOut:
        return checkScreen<kIsFadedOut>(screen) || checkScreen<kIsFadingOut>(screen);
    case FadeState_FadedIn:
        return checkScreen<kIsFadedIn>(screen);
    case FadeState_FadingIn:
        return checkScreen<kIsFadedIn>(screen) || checkScreen<kIsFadingIn>(screen);
    default:
        return false;
    }
}

} // namespace

void CheckFadeState::loadParams() {
    getDynamicParam(&mFadeType, "FadeType");
    getDynamicParam(&mState, "State");
}

void CheckFadeState::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "FadeType");
    loadInt(arg.param_accessor, "State");
}

s32 CheckFadeState::doQuery() {
    constexpr u32 kUiScreenMgr = 0x1047e650u;
    constexpr u32 kFadeScreen = 0x45;
    constexpr u32 kDemoFadeScreen = 0x4e;
    const auto* screen_mgr = detail::readGlobalPtr<action::UiScreenMgrView>(kUiScreenMgr);
    if (screen_mgr == nullptr)
        return 0;
    void* screen = nullptr;
    const auto type = static_cast<u32>(static_cast<s32>(*mFadeType));
    if (type == FadeType_Screen)
        screen = getFadeScreen<0x10486f94u, 0x10488388u>(*screen_mgr, kFadeScreen);
    else if (type == FadeType_Demo)
        screen = getFadeScreen<0x10486f70u, 0x10486f74u>(*screen_mgr, kDemoFadeScreen);
    if (screen == nullptr)
        return 0;
    return isInFadeState(screen, static_cast<u32>(static_cast<s32>(*mState))) ? 1 : 0;
}

BOTW_EXPORT_OVERLOAD(0x02a5d38c, void (CheckFadeState::*)(const evfl::QueryArg&),
                     &CheckFadeState::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5d414, void (CheckFadeState::*)(), &CheckFadeState::loadParams);
BOTW_EXPORT(0x02a5d10c, &CheckFadeState::doQuery);

} // namespace uking::query
