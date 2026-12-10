// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetGetFlagByActorName.h"

namespace uking::action {

bool SetGetFlagByActorName::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4e4u, 0x1048a4e8u, 0x1009b1dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a4ccu, 0x1048a4d0u, 0x1009b1ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009b1bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009b1acu>>(type);
}

bool SetGetFlagByActorName::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023a3f54u, this, heap);
}

void SetGetFlagByActorName::loadParams_() {
    botw::abi::call<void>(0x023a3f5cu, this);
    getDynamicParam(&mActorName_d, "ActorName");
}

BOTW_EXPORT(0x023a57b4, &SetGetFlagByActorName::loadParams_);
BOTW_EXPORT(0x023a57b0, &SetGetFlagByActorName::init_);
BOTW_EXPORT(0x023a5158, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023a3c14u>);
BOTW_EXPORT(0x023a5f84, &SetGetFlagByActorName::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
