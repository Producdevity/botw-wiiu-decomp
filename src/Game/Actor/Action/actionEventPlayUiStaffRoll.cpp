// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiStaffRoll.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

void EventPlayUiStaffRoll::leave_() {
    if (static_cast<s32>(*mClipIndex_d) < 0)
        return;
    if (auto* screen = dynamicCastUiScreen<void, 0x10486700u, 0x10486f80u, 0x10040a7cu>(70u)) {
        detail::vcallAt<void>(screen, 0x0c, 0x264);
    }
}

void EventPlayUiStaffRoll::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mStartIdx_d, "StartIdx");
}

bool EventPlayUiStaffRoll::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488454u, 0x10488458u, 0x10040a5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10040a4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10040a3cu>>(type);
}

void EventPlayUiStaffRoll::calc_() {
    constexpr u32 kStaffRollScreen = 0x46;
    constexpr u32 kEventMgr = 0x1046d3acu;
    constexpr u32 kGetClipFrame = 0x031ca378u;
    constexpr u32 kIsScreenHidden = 0x03a3e880u;
    constexpr s32 kIsFailed = 0x24;
    constexpr s32 kIsFinished = 0x2c;
    constexpr s32 kSetFrame = 0x254;
    if (detail::vcallAt<u32>(this, 0x0c, kIsFinished) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, kIsFailed) != 0u) {
        return;
    }
    auto* screen =
        dynamicCastUiScreen<void, 0x10486700u, 0x10486f80u, 0x10040a7cu>(kStaffRollScreen);
    if (screen == nullptr) {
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
    detail::vcallAt<void>(screen, 0x0c, kSetFrame, frame >= 0.0f ? frame : 0.0f);
}

BOTW_EXPORT(0x021b4928, &constructAction<EventPlayUiStaffRoll, 0x10040ca4u>);
BOTW_EXPORT(0x021b4998, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b4d64, &EventPlayUiStaffRoll::leave_);
BOTW_EXPORT(0x021b4e24, &EventPlayUiStaffRoll::loadParams_);
BOTW_EXPORT(0x021b5c88, &EventPlayUiStaffRoll::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021b4bfc, &EventPlayUiStaffRoll::calc_);

} // namespace uking::action
