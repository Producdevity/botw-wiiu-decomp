// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventWaitFrameAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventWaitFrameAction::loadParams_() { getDynamicParam(&mFrame_d, "Frame"); }

bool EventWaitFrameAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fda8u, 0x10492cb4u, 0x102a67d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a67c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a67b0u>>(type);
}

void EventWaitFrameAction::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x14), -1.0f);
    f32 fval_3 = detail::readField<f32>(this, 0x14);
    if (fval_3 > 0.0f) {
        return;
    }
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x032bab30, &EventWaitFrameAction::calc_);
BOTW_EXPORT(0x032baa98, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032babc8, &EventWaitFrameAction::loadParams_);
BOTW_EXPORT(0x032bafa4, &EventWaitFrameAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
