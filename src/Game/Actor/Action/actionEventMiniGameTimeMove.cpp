// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventMiniGameTimeMove.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventMiniGameTimeMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883dcu, 0x104883e0u, 0x1003eec4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003eeb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003eea4u>>(type);
}

void EventMiniGameTimeMove::calc_() { botw::abi::tail_call<void>(0x030ea2ccu, this); }

void EventMiniGameTimeMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x030773e0u, this, params);
    detail::setFinished(this);
}

BOTW_EXPORT(0x021a9bb4, &EventMiniGameTimeMove::enter_);
BOTW_EXPORT(0x021a9be8, &EventMiniGameTimeMove::calc_);
BOTW_EXPORT(0x021a9af4, &constructAction<EventMiniGameTimeMove, 0x1003eee8u>);
BOTW_EXPORT(0x021a9b58, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a9ea8, &EventMiniGameTimeMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
