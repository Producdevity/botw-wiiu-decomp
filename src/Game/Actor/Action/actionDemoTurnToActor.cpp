// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoTurnToActor.h"

namespace uking::action {

bool DemoTurnToActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e88u, 0x10487e84u, 0x10030c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e80u, 0x10487e7cu, 0x10030c7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e78u, 0x10487e74u, 0x10030c6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10030c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10030c4cu>>(type);
}

bool DemoTurnToActor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x03117f84u, this, heap);
}
void DemoTurnToActor::calc_() { botw::abi::tail_call<void>(0x03117ff4u, this); }
void DemoTurnToActor::leave_() { botw::abi::tail_call<void>(0x03117ff8u, this); }

void DemoTurnToActor::loadParams_() {
    botw::abi::call<void>(0x03118038u, this);
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

BOTW_EXPORT(0x0215ab1c, &DemoTurnToActor::init_);
BOTW_EXPORT(0x0215b0ec, &DemoTurnToActor::calc_);
BOTW_EXPORT(0x0215b0f0, &DemoTurnToActor::leave_);
BOTW_EXPORT(0x0215b0f4, &DemoTurnToActor::loadParams_);
BOTW_EXPORT(0x0215b748, &DemoTurnToActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
