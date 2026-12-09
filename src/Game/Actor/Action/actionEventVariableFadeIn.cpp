// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventVariableFadeIn.h"

namespace uking::action {

bool EventVariableFadeIn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885c8u, 0x104885ccu, 0x100446b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104885c0u, 0x104885c4u, 0x100446a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10044690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10044680u>>(type);
}

bool EventVariableFadeIn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021c6c40u, this, heap);
}
void EventVariableFadeIn::loadParams_() { botw::abi::tail_call<void>(0x021c6f70u, this); }

BOTW_EXPORT(0x021c8120, &EventVariableFadeIn::init_);
BOTW_EXPORT(0x021c86a8, &EventVariableFadeIn::loadParams_);
BOTW_EXPORT(0x021c80cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021c6becu>);
BOTW_EXPORT(0x021c8e64, &EventVariableFadeIn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
