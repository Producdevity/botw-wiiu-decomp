// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventFadeIn.h"

namespace uking::action {

bool EventFadeIn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488394u, 0x10488398u, 0x1003e284u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048838cu, 0x10488390u, 0x1003e274u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003e264u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003e254u>>(type);
}

bool EventFadeIn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021a4674u, this, heap);
}
void EventFadeIn::loadParams_() { botw::abi::tail_call<void>(0x021a4840u, this); }

BOTW_EXPORT(0x021a51b4, &EventFadeIn::init_);
BOTW_EXPORT(0x021a5b10, &EventFadeIn::loadParams_);
BOTW_EXPORT(0x021a5160, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021a4620u>);
BOTW_EXPORT(0x021a5c08, &EventFadeIn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
