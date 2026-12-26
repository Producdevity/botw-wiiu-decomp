// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiOneTimeAnimAction.h"
#include "Game/Actor/Action/actorCastView.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

using OneTimeAnimScreenTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10486700u, 0x10486f80u, 0x10040374u>;

} // namespace

void EventPlayUiOneTimeAnimAction::calc_() {
    if (detail::vcallAt<bool>(this, 0x0c, 0x2c) || detail::vcallAt<bool>(this, 0x0c, 0x24))
        return;

    u8* ui_mgr = detail::readGlobalPtr<u8>(0x1047e650u);
    const u32 idx = detail::readField<u32>(this, 0x24);
    const u32 count = detail::readField<u32>(ui_mgr, 0x14);
    const auto* screens = detail::readPtr<gptr<u8>>(ui_mgr, 0x18);
    u8* screen = detail::ptrOf(screens[idx < count ? idx : 0u]);

    const auto* rtti = OneTimeAnimScreenTypeNode::get();
    if (screen && !detail::vcallAt<bool>(screen, 0x0c, 0x14, rtti))
        screen = nullptr;

    u8* target_screen = detail::readPtr<u8>(this, 0x28);
    if (screen != target_screen) {
        detail::setFailed(this);
        return;
    }

    const s32 clip_index = static_cast<s32>(*detail::ptrOf(mClipIndex_d));
    if (clip_index >= 0) {
        u8* fade_mgr = detail::readGlobalPtr<u8>(0x1046d3acu);
        const f32 raw_val = botw::abi::call<f32>(0x031ca378u, fade_mgr, clip_index);
        const f32 fallback = detail::readGlobal<f32>(0x10040580u);
        const f32 anim_val = (raw_val >= 0.0f) ? raw_val : fallback;
        detail::vcallAt<void>(target_screen, 0x0c, 0x274, anim_val);
    }
}

void EventPlayUiOneTimeAnimAction::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mScreenName_d, "ScreenName");
    getDynamicParam(&mAnimName_d, "AnimName");
}

bool EventPlayUiOneTimeAnimAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488438u, 0x1048843cu, 0x100402ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100402dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100402ccu>>(type);
}

void EventPlayUiOneTimeAnimAction::leave_() {
    constexpr s32 kStopAnimation = 0x27c;
    const auto* screen =
        dynamicCastUiScreen<void, 0x10486700u, 0x10486f80u, 0x10040374u>(mScreenId);
    auto* animated_screen = detail::ptrOf(mScreen);
    if (screen != animated_screen)
        detail::setFailed(this);
    else if (animated_screen != nullptr)
        detail::vcallAt<void>(animated_screen, 0x0c, kStopAnimation);
}

BOTW_EXPORT(0x021b2000, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b2250, &EventPlayUiOneTimeAnimAction::calc_);
BOTW_EXPORT(0x021b2488, &EventPlayUiOneTimeAnimAction::loadParams_);
BOTW_EXPORT(0x021b36ec, &EventPlayUiOneTimeAnimAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021b2398, &EventPlayUiOneTimeAnimAction::leave_);

} // namespace uking::action
