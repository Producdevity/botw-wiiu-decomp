// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventMiniGameTime.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventMiniGameTime::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 mode = static_cast<s32>(*detail::ptrOf(mCountMode_d));
    auto* mgr = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046d6c8u)));
    if (mode == 0u) {
        const s32 maxTime = *detail::ptrOf(mMaxTime_d);
        s32 millis = 5999999;
        if (maxTime >= 0)
            millis = static_cast<s32>(static_cast<u32>(maxTime) * 1000u);
        botw::abi::call<void>(0x032bd93cu, mgr, millis);
        if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsShowTimeUI_d)) != 0)
            botw::abi::call<void>(0x030772a0u, 0u);
    } else if (mode == 1u) {
        const s32 startTime = *detail::ptrOf(mCountStartTime_d);
        botw::abi::call<void>(0x032bd984u, mgr,
                              static_cast<s32>(static_cast<u32>(startTime) * 1000u));
        if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsShowTimeUI_d)) != 0)
            botw::abi::call<void>(0x030772a0u, 1u);
    } else if (mode != 2u) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    const s32 time = botw::abi::call<s32>(0x032bd7f4u, mgr);
    botw::abi::call<void>(0x0307731cu, static_cast<u32>(time >> 31), static_cast<u32>(time));
    detail::setFinished(this);
}

void EventMiniGameTime::loadParams_() {
    getDynamicParam(&mCountMode_d, "CountMode");
    getDynamicParam(&mCountStartTime_d, "CountStartTime");
    getDynamicParam(&mMaxTime_d, "MaxTime");
    getDynamicParam(&mIsShowTimeUI_d, "IsShowTimeUI");
}

bool EventMiniGameTime::init_(sead::Heap* heap) { return true; }

void EventMiniGameTime::leave_() {}

bool EventMiniGameTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883d4u, 0x104883d8u, 0x1003ed4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003ed3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003ed2cu>>(type);
}

BOTW_EXPORT(0x021a8e08, &EventMiniGameTime::enter_);
BOTW_EXPORT(0x021a8f48, &EventMiniGameTime::loadParams_);

BOTW_EXPORT(0x021a8d1c, &constructAction<EventMiniGameTime, 0x1003eda4u>);
BOTW_EXPORT(0x021a8dac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a8e00, &EventMiniGameTime::init_);
BOTW_EXPORT(0x021a8f44, &EventMiniGameTime::leave_);
BOTW_EXPORT(0x021a9a38, &EventMiniGameTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
