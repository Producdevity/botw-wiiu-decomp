// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIchigekiHeartUiOpen.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct ScreenManagerView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mScreenCount;
    gptr<gptr<void>> mScreens;
};
BOTW_CHECK_OFFSET(ScreenManagerView, mScreenCount, 0x14);
BOTW_CHECK_OFFSET(ScreenManagerView, mScreens, 0x18);

void* findHeartGaugeScreen() {
    auto* uiMgr = detail::readGlobalPtr<ScreenManagerView>(0x1047e650u);
    const u32 idx = static_cast<u32>(uiMgr->mScreenCount) > 36u ? 36u : 0u;
    auto* screen = detail::ptrOf(detail::ptrOf(uiMgr->mScreens)[idx]);

    auto* guard = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486fe4u));
    auto* typeInfo = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486fe8u));
    if (static_cast<u32>(*guard) == 0u) {
        *typeInfo = 0x1000ecf4u;
        *guard = 1u;
    }
    if (!screen || detail::vcallAt<u32>(screen, 0x0c, 0x14, typeInfo) == 0u) {
        return nullptr;
    }
    return screen;
}

} // namespace

bool IchigekiHeartUiOpen::oneShot_() {
    if (auto* screen = findHeartGaugeScreen()) {
        if (botw::abi::call<u32>(0x03a3e880u, screen) == 0u) {
            detail::vcallAt<void>(screen, 0x0c, 0x2c, 1u);
        }
        return true;
    }
    botw::abi::call<void>(0x03080a14u, 36u, 0u);
    if (auto* screen = findHeartGaugeScreen()) {
        detail::vcallAt<void>(screen, 0x0c, 0x2c, 1u);
    }
    return true;
}

bool IchigekiHeartUiOpen::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487014u, 0x10487018u, 0x1000ecb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000eca4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000ec94u>>(type);
}

BOTW_EXPORT(0x0207fff8, &constructAction<IchigekiHeartUiOpen, 0x1000ed18u>);
BOTW_EXPORT(0x0208005c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020800b0, &IchigekiHeartUiOpen::oneShot_);
BOTW_EXPORT(0x02080504, &IchigekiHeartUiOpen::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
