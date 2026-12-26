// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiScreenAction.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventPlayUiScreenAction::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mScreenName_d, "ScreenName");
}

bool EventPlayUiScreenAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488440u, 0x10492c9cu, 0x102a5d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5d34u>>(type);
}

void EventPlayUiScreenAction::calc_() {
    constexpr u32 kGetScreen = 0x032b6d30u;
    constexpr u32 kIsScreenHidden = 0x03a3e880u;
    constexpr u32 kEventMgr = 0x1046d3acu;
    constexpr u32 kGetClipFrame = 0x031ca378u;
    constexpr s32 kIsFailed = 0x24;
    constexpr s32 kIsFinished = 0x2c;
    constexpr s32 kSetFrame = 0x254;
    if (detail::vcallAt<u32>(this, 0x0c, kIsFinished) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, kIsFailed) != 0u) {
        return;
    }
    auto* screen = detail::ptrOf(mScreen);
    if (botw::abi::call<void*>(kGetScreen, this, static_cast<u32>(mScreenId)) != screen) {
        detail::setFailed(this);
        return;
    }
    const s32 clip = *mClipIndex_d;
    if (clip < 0) {
        if (botw::abi::call<u32>(kIsScreenHidden, screen) != 0u)
            detail::setFinished(this);
        return;
    }
    const f32 frame = botw::abi::call<f32>(kGetClipFrame, detail::readGlobalPtr(kEventMgr), clip);
    detail::vcallAt<void>(detail::ptrOf(mScreen), 0x0c, kSetFrame, frame >= 0.0f ? frame : 0.0f);
}

BOTW_EXPORT(0x032b6cd4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b70f0, &EventPlayUiScreenAction::loadParams_);
BOTW_EXPORT(0x032b8634, &EventPlayUiScreenAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b6f84, &EventPlayUiScreenAction::calc_);

} // namespace uking::action
