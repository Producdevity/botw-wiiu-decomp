// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventFadeOut.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventFadeOut::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048839cu, 0x104883a0u, 0x1003e4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048838cu, 0x10488390u, 0x1003e4a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003e490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003e480u>>(type);
}

bool EventFadeOut::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021a4674u, this, heap);
}
void EventFadeOut::loadParams_() { botw::abi::tail_call<void>(0x021a4840u, this); }

BOTW_EXPORT(0x021a5f7c, &EventFadeOut::init_);
BOTW_EXPORT(0x021a6928, &EventFadeOut::loadParams_);
BOTW_EXPORT(0x021a5f28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021a4620u>);
BOTW_EXPORT(0x021a6a20, &EventFadeOut::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021a5ec4, &constructActionWithPad<EventFadeOut, 0x1003e5b0u, 0x021a4568u, 0x10u>);

} // namespace uking::action
