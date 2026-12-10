// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventVariableFadeOut.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventVariableFadeOut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885d0u, 0x104885d4u, 0x10044a18u>,
        sead::RuntimeTypeInfo::TypeNode<0x104885c0u, 0x104885c4u, 0x10044a08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100449f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100449e8u>>(type);
}

bool EventVariableFadeOut::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021c6c40u, this, heap);
}
void EventVariableFadeOut::loadParams_() { botw::abi::tail_call<void>(0x021c6f70u, this); }

BOTW_EXPORT(0x021c9058, &EventVariableFadeOut::init_);
BOTW_EXPORT(0x021c91e8, &EventVariableFadeOut::loadParams_);
BOTW_EXPORT(0x021c9004, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021c6becu>);
BOTW_EXPORT(0x021c99a4, &EventVariableFadeOut::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021c8fa0,
            &constructActionWithPad<EventVariableFadeOut, 0x10044c20u, 0x021c6b5cu, 0x10u>);

} // namespace uking::action
