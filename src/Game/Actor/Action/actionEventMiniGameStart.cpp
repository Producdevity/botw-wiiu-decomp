// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventMiniGameStart.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventMiniGameStart::loadParams_() { getDynamicParam(&mTextType_d, "TextType"); }

bool EventMiniGameStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883ccu, 0x104883d0u, 0x1003ebfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003ebecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003ebdcu>>(type);
}

void EventMiniGameStart::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mTextType_d), 0x0);
    botw::abi::tail_call<void>(0x03076ee8u, val_1);
}

void EventMiniGameStart::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x03076fecu, this);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x021a8618, &EventMiniGameStart::enter_);
BOTW_EXPORT(0x021a8624, &EventMiniGameStart::calc_);
BOTW_EXPORT(0x021a8550, &constructAction<EventMiniGameStart, 0x1003ec2cu>);
BOTW_EXPORT(0x021a85bc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a8670, &EventMiniGameStart::loadParams_);
BOTW_EXPORT(0x021a8c60, &EventMiniGameStart::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
