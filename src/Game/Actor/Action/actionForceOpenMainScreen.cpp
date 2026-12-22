// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceOpenMainScreen.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "botw/globals.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

struct ScreenMgrView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mScreenCount{};
    gptr<gptr<void>> mScreens{};
};
BOTW_CHECK_OFFSET(ScreenMgrView, mScreenCount, 0x14);
BOTW_CHECK_OFFSET(ScreenMgrView, mScreens, 0x18);

} // namespace

bool ForceOpenMainScreen::oneShot_() {
    auto* mgr = rawPtr(botw::global_at<gptr<ScreenMgrView>, 0x1047e650u>());
    gptr<void>* slot = rawPtr(mgr->mScreens);
    if (0x25u < static_cast<u32>(mgr->mScreenCount))
        slot += 0x25;
    void* screen = rawPtr(*slot);
    if (screen != nullptr && botw::abi::call<s32>(0x03a3e8acu, screen) == 0 &&
        botw::abi::call<s32>(0x03a3e880u, screen) == 0) {
        detail::vcallAt<void>(screen, 0x0c, 0x2c, 1);
    }
    return true;
}

bool ForceOpenMainScreen::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048876cu, 0x10488770u, 0x10049e90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10049e80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10049e70u>>(type);
}

BOTW_EXPORT(0x021deefc, &constructAction<ForceOpenMainScreen, 0x10049ea8u>);
BOTW_EXPORT(0x021def60, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021defb4, &ForceOpenMainScreen::oneShot_);
BOTW_EXPORT(0x021df12c, &ForceOpenMainScreen::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
