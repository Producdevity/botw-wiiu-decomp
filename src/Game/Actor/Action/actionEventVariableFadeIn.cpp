// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventVariableFadeIn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ScreenManagerView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mScreenCount;
    gptr<gptr<void>> mScreens;
};
BOTW_CHECK_OFFSET(ScreenManagerView, mScreenCount, 0x14);
BOTW_CHECK_OFFSET(ScreenManagerView, mScreens, 0x18);

} // namespace

bool EventVariableFadeIn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885c8u, 0x104885ccu, 0x100446b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104885c0u, 0x104885c4u, 0x100446a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10044690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10044680u>>(type);
}

bool EventVariableFadeIn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021c6c40u, this, heap);
}

void EventVariableFadeIn::calc_() {
    const s32 fade_type = static_cast<s32>(*detail::ptrOf(mFadeType_d));
    if (fade_type < 0) {
        return;
    }

    void* event_mgr = detail::readGlobalPtr(0x1046d3acu);
    const f32 progress = botw::abi::call<f32>(0x031ca378u, event_mgr, fade_type);
    const f32 threshold = detail::readGlobal<f32>(0x100448dcu);

    void* screen = nullptr;
    if (mUseAlternateScreen == 0) {
        screen = botw::abi::call<void*>(0x021c6c48u, this);
    } else {
        auto* ui_mgr = detail::readGlobalPtr<ScreenManagerView>(0x1047e650u);
        const u32 idx = static_cast<u32>(ui_mgr->mScreenCount) > 78u ? 78u : 0u;
        screen = detail::ptrOf(detail::ptrOf(ui_mgr->mScreens)[idx]);

        auto* guard = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486f70u));
        auto* type_info = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486f74u));
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *type_info = 0x100446e0u;
        }
        if (screen && detail::vcallAt<u32>(screen, 0x0c, 0x14, type_info) == 0u) {
            screen = nullptr;
        }
    }

    if (!(progress < threshold)) {
        detail::vcallAt<void>(screen, 0x0c, 0x254, progress);
    }
}

void EventVariableFadeIn::leave_() {
    const s32 fadeType = static_cast<s32>(*detail::ptrOf(mFadeType_d));
    if (fadeType < 0) {
        return;
    }
    auto* eventMgr = detail::readGlobalPtr<void>(0x1046d3acu);
    botw::abi::call<void>(0x031cb974u, eventMgr, fadeType);

    void* screen = nullptr;
    if (mUseAlternateScreen == 0) {
        screen = botw::abi::call<void*>(0x021c6c48u, this);
    } else {
        auto* uiMgr = detail::readGlobalPtr<ScreenManagerView>(0x1047e650u);
        const u32 idx = static_cast<u32>(uiMgr->mScreenCount) > 78u ? 78u : 0u;
        screen = detail::ptrOf(detail::ptrOf(uiMgr->mScreens)[idx]);

        auto* guard = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486f70u));
        auto* typeInfo = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486f74u));
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *typeInfo = 0x100446e0u;
        }
        if (screen && detail::vcallAt<u32>(screen, 0x0c, 0x14, typeInfo) == 0u) {
            screen = nullptr;
        }
    }
    detail::vcallAt<void>(screen, 0x0c, 0x264);
    detail::vcallAt<void>(screen, 0x0c, 0x34, -4);
}

void EventVariableFadeIn::loadParams_() { botw::abi::tail_call<void>(0x021c6f70u, this); }

BOTW_EXPORT(0x021c8120, &EventVariableFadeIn::init_);
BOTW_EXPORT(0x021c8408, &EventVariableFadeIn::calc_);
BOTW_EXPORT(0x021c8570, &EventVariableFadeIn::leave_);
BOTW_EXPORT(0x021c86a8, &EventVariableFadeIn::loadParams_);
BOTW_EXPORT(0x021c80cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021c6becu>);
BOTW_EXPORT(0x021c8e64, &EventVariableFadeIn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
