// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDisappearCheckPointNum.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventDisappearCheckPointNum::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488350u, 0x10488354u, 0x1003d7dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d7ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d7bcu>>(type);
}

bool EventDisappearCheckPointNum::oneShot_() {
    botw::abi::call<void>(0x03077754u, this);
    return true;
}

BOTW_EXPORT(0x021a25f4, &EventDisappearCheckPointNum::oneShot_);
BOTW_EXPORT(0x021a253c, &constructAction<EventDisappearCheckPointNum, 0x1003d800u>);
BOTW_EXPORT(0x021a25a0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a28dc, &EventDisappearCheckPointNum::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
