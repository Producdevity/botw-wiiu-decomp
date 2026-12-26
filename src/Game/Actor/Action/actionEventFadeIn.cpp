// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventFadeIn.h"
#include "Game/Actor/Action/actionCommon.h"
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
BOTW_EXPORT(0x021a5b10, &EventFadeIn::loadParams_);
BOTW_EXPORT(0x021a5160, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021a4620u>);
BOTW_EXPORT(0x021a5c08, &EventFadeIn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021a59b4, &EventFadeIn::calc_);

} // namespace uking::action
