// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetGetFlag.h"

namespace uking::action {

bool SetGetFlag::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4dcu, 0x1048a4e0u, 0x1009afa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a4ccu, 0x1048a4d0u, 0x1009af98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009af88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009af78u>>(type);
}

bool SetGetFlag::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023a3f54u, this, heap);
}
void SetGetFlag::loadParams_() { botw::abi::tail_call<void>(0x023a3f5cu, this); }

BOTW_EXPORT(0x023a4a7c, &SetGetFlag::init_);
BOTW_EXPORT(0x023a4a80, &SetGetFlag::loadParams_);
BOTW_EXPORT(0x023a4858, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023a3c14u>);
BOTW_EXPORT(0x023a4d60, &SetGetFlag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
