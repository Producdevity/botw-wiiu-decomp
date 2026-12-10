// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventMiniGameFinish.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventMiniGameFinish::loadParams_() { getDynamicParam(&mTextType_d, "TextType"); }

bool EventMiniGameFinish::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883bcu, 0x104883c0u, 0x1003e95cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003e94cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003e93cu>>(type);
}

bool EventMiniGameFinish::oneShot_() { return botw::abi::tail_call<bool>(0x03077760u, this); }

BOTW_EXPORT(0x021a7714, &EventMiniGameFinish::oneShot_);
BOTW_EXPORT(0x021a7654, &constructAction<EventMiniGameFinish, 0x1003e98cu>);
BOTW_EXPORT(0x021a76c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a7720, &EventMiniGameFinish::loadParams_);
BOTW_EXPORT(0x021a7d14, &EventMiniGameFinish::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
