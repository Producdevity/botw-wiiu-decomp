// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiOPTextAction.h"
#include "Game/Actor/Action/actorCastView.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventPlayUiOPTextAction::leave_() {
    detail::vcallAt<void>(detail::ptrOf(mUiObj), 0x0c, 0x264);
}

void EventPlayUiOPTextAction::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mTextType_d, "TextType");
}

bool EventPlayUiOPTextAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048844cu, 0x10488450u, 0x100406dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100406ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100406bcu>>(type);
}

void EventPlayUiOPTextAction::calc_() {
    constexpr u32 kOpeningTextScreen = 0x51;
    constexpr u32 kEventMgr = 0x1046d3acu;
    constexpr u32 kGetClipFrame = 0x031ca378u;
    constexpr u32 kIsScreenHidden = 0x03a3e880u;
    constexpr s32 kIsFailed = 0x24;
    constexpr s32 kIsFinished = 0x2c;
    constexpr s32 kSetFrame = 0x254;
    constexpr s32 kEventFlags = 0x175d0;
    constexpr u32 kEventFlags_Skipping = 0x800;
    if (detail::vcallAt<u32>(this, 0x0c, kIsFinished) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, kIsFailed) != 0u) {
        return;
    }
    if (dynamicCastUiScreen<void, 0x10486700u, 0x10486f80u, 0x100406fcu>(kOpeningTextScreen) !=
        detail::ptrOf(mUiObj)) {
        const u32 flags = detail::readField<u32>(detail::readGlobalPtr(kEventMgr), kEventFlags);
        if ((flags & kEventFlags_Skipping) == 0u)
            detail::setFailed(this);
        return;
    }
    const s32 clip = *mClipIndex_d;
    if (clip < 0) {
        if (botw::abi::call<u32>(kIsScreenHidden, detail::ptrOf(mUiObj)) != 0u)
            detail::setFinished(this);
        return;
    }
    const f32 frame = botw::abi::call<f32>(kGetClipFrame, detail::readGlobalPtr(kEventMgr), clip);
    detail::vcallAt<void>(detail::ptrOf(mUiObj), 0x0c, kSetFrame, frame >= 0.0f ? frame : 0.0f);
}

BOTW_EXPORT(0x021b385c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b3c28, &EventPlayUiOPTextAction::leave_);
BOTW_EXPORT(0x021b3c3c, &EventPlayUiOPTextAction::loadParams_);
BOTW_EXPORT(0x021b482c, &EventPlayUiOPTextAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021b3aa0, &EventPlayUiOPTextAction::calc_);

} // namespace uking::action
