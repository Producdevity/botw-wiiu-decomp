// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDisableContactIdle.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventDisableContactIdle::loadParams_() { getDynamicParam(&mContactType_d, "ContactType"); }

bool EventDisableContactIdle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488330u, 0x10488334u, 0x1003d3f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d3e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d3d8u>>(type);
}

void EventDisableContactIdle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x64);
    u32 val_3 = detail::readField<u32>(this, 0x14);
    detail::writeField<u32>(this, 0x18, static_cast<u32>(val_2));
    botw::abi::tail_call<void>(0x03487098u, val_1, val_3);
}

void EventDisableContactIdle::calc_() {
    mFlags.set(Flag_Changeable);
    detail::setFinished(this);
}

void EventDisableContactIdle::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(this, 0x18);
    botw::abi::call<void>(0x03487098u, val_1, val_2);
    detail::writeField<u32>(this, 0x18, static_cast<u32>(0u));
}

BOTW_EXPORT(0x021a14fc, &EventDisableContactIdle::enter_);
BOTW_EXPORT(0x021a1520, &EventDisableContactIdle::calc_);
BOTW_EXPORT(0x021a1530, &EventDisableContactIdle::leave_);
BOTW_EXPORT(0x021a1578, &EventDisableContactIdle::loadParams_);
BOTW_EXPORT(0x021a1a14, &EventDisableContactIdle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
