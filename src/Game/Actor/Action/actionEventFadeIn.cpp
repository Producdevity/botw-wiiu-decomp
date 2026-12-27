// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventFadeIn.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

bool EventFadeIn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488394u, 0x10488398u, 0x1003e284u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048838cu, 0x10488390u, 0x1003e274u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003e264u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003e254u>>(type);
}

bool EventFadeIn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021a4674u, this, heap);
}
void EventFadeIn::loadParams_() { botw::abi::tail_call<void>(0x021a4840u, this); }

void EventFadeIn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* main_screen = botw::abi::call<void*>(0x021a467cu, this);
    void* demo_screen = ui_detail::acquireUiScreen(78u, 0x10486f70u, 0x10486f74u, 0x1003e31cu);

    botw::GuestLocal<sead::FixedSafeString<128>> str1;
    ui_detail::initFixedSafeString(str1, 0x1003e2c4u, true);
    botw::GuestLocal<sead::FixedSafeString<128>> str2;
    ui_detail::initFixedSafeString(str2, 0x1003e2c4u, true);
    botw::abi::call<void>(0x031f6aa0u, detail::ptrOf(mActor), str1.ptr(), str2.ptr());

    bool need_reset = false;
    bool skip_extra = false;
    if (ui_detail::findSubstring(*str1, sead::SafeString::fromGuestAddr(0x1003e32cu)) != -1) {
        if (!ui_detail::safeStringEqual(*str1, sead::SafeString::fromGuestAddr(0x1003e33cu)) &&
            !ui_detail::safeStringEqual(*str1, sead::SafeString::fromGuestAddr(0x1003e348u))) {
            need_reset = true;
            skip_extra = true;
        }
    }
    if (!skip_extra) {
        need_reset =
            ui_detail::safeStringEqual(*str1, sead::SafeString::fromGuestAddr(0x1003e354u)) ||
            ui_detail::safeStringEqual(*str1, sead::SafeString::fromGuestAddr(0x1003e360u)) ||
            ui_detail::safeStringEqual(*str1, sead::SafeString::fromGuestAddr(0x1003e36cu));
    }
    if (need_reset) {
        detail::vcallAt<void>(demo_screen, 0x0c, 0x34, -4);
    }

    const bool use_demo = botw::abi::call<u32>(0x03a3e880u, main_screen) == 0u &&
                          botw::abi::call<u32>(0x03a3e8acu, main_screen) == 0u;
    void* target = use_demo ? demo_screen : main_screen;
    if (use_demo) {
        botw::abi::call<void>(0x035f3ffcu, target, 3u);
        detail::writeField<u32>(target, 0x560, 0u);
    } else {
        botw::abi::call<void>(0x035f2a94u, target, 3u);
        detail::writeField<u32>(target, 0x1ec, 0u);
    }

    const u32 fade_type = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mFadeType_d)));
    if (fade_type > 2u) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }

    const u32 table_addr = use_demo ? 0x1003e337u : 0x1003e334u;
    const u8 fade_arg = detail::readGlobal<u8>(table_addr + fade_type);
    botw::abi::call<void>(use_demo ? 0x035f3ffcu : 0x035f2a94u, target, static_cast<u32>(fade_arg));

    const s32 mode = static_cast<s32>(*detail::ptrOf(mFadeMode_d));
    if (mode != 0 && mode != 1) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }

    const u32 dir = (mode == 0) ? 1u : 0u;
    botw::abi::call<void>(use_demo ? 0x035f3d7cu : 0x035f2888u, target, dir);
    detail::vcallAt<void>(target, 0x0c, 0x34, -1);
    mIsDemoFade = use_demo ? 1u : 0u;

    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) == 0u) {
        (void)detail::vcallAt<u32>(this, 0x0c, 0x24);
    }
}

void EventFadeIn::calc_() {
    constexpr u32 kFadeDemoScreen = 0x4e;
    constexpr u32 kGetFadeScreen = 0x021a467cu;
    constexpr u32 kIsFadedIn = 0x03a3e4dcu;
    constexpr u32 kIsFading = 0x03a3e8e8u;
    constexpr s32 kIsFailed = 0x24;
    constexpr s32 kIsFinished = 0x2c;
    if (detail::vcallAt<u32>(this, 0x0c, kIsFinished) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, kIsFailed) != 0u) {
        return;
    }
    auto* screen =
        mIsDemoFade != 0u
            ? dynamicCastUiScreen<void, 0x10486f70u, 0x10486f74u, 0x1003e31cu>(kFadeDemoScreen)
            : botw::abi::call<void*>(kGetFadeScreen);
    if (botw::abi::call<u32>(kIsFadedIn, screen) != 0u) {
        detail::setFinished(this);
        mFlags.set(Flag_Changeable);
    } else if (botw::abi::call<u32>(kIsFading, screen) == 0u) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
    }
}

BOTW_EXPORT(0x021a51b4, &EventFadeIn::init_);
BOTW_EXPORT(0x021a51b8, &EventFadeIn::enter_);
BOTW_EXPORT(0x021a5b10, &EventFadeIn::loadParams_);
BOTW_EXPORT(0x021a5160, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021a4620u>);
BOTW_EXPORT(0x021a5c08, &EventFadeIn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021a59b4, &EventFadeIn::calc_);

} // namespace uking::action
