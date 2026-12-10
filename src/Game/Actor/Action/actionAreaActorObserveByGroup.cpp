// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaActorObserveByGroup.h"

namespace uking::action {

bool AreaActorObserveByGroup::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487624u, 0x10487628u, 0x1001b894u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487614u, 0x10487618u, 0x1001b884u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1001b874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b854u>>(type);
}

bool AreaActorObserveByGroup::init_(sead::Heap* heap) {
    constexpr u32 kCallbackAddrs[5] = {
        0x020dd0bcu, 0x020dd0ccu, 0x020dd0d4u, 0x020dd0dcu, 0x020dd1a4u,
    };
    for (s32 i = 0; i < 5; ++i) {
        mCallbacks[i].mObject = this;
        mCallbacks[i].mMethod.delta = 0;
        mCallbacks[i].mMethod.index = -1;
        mCallbacks[i].mMethod.fn_or_vptr_off = kCallbackAddrs[i];
    }
    botw::abi::call<void>(0x020dcf08u, this);
    return botw::abi::call<bool>(0x03280028u, this, heap);
}

BOTW_EXPORT(0x020dcf18, &AreaActorObserveByGroup::init_);
BOTW_EXPORT(0x020dd398, &AreaActorObserveByGroup::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
