// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceGetUpFreeze.h"

namespace uking::action {

bool ForceGetUpFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048873cu, 0x10488740u, 0x10049920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x10049910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100498f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100498e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100498d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100498c0u>>(type);
}

bool ForceGetUpFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02231b00u, this, heap);
}
void ForceGetUpFreeze::leave_() { botw::abi::tail_call<void>(0x022321ecu, this); }

void ForceGetUpFreeze::loadParams_() {
    botw::abi::call<void>(0x02232514u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x021ddbd8, &ForceGetUpFreeze::loadParams_);
BOTW_EXPORT(0x021dd974, &ForceGetUpFreeze::init_);
BOTW_EXPORT(0x021ddbd4, &ForceGetUpFreeze::leave_);
BOTW_EXPORT(0x021dd920, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022319d8u>);
BOTW_EXPORT(0x021ddd20, &ForceGetUpFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
