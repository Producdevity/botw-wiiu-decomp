// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFireWood.h"

namespace uking::action {

bool FireWood::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880e0u, 0x104880e4u, 0x10046164u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880d8u, 0x104880dcu, 0x10046154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10046144u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10046134u>>(type);
}

bool FireWood::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d052cu, this, heap);
}
void FireWood::leave_() { botw::abi::tail_call<void>(0x021d06a0u, this); }

BOTW_EXPORT(0x021d0afc, &FireWood::init_);
BOTW_EXPORT(0x021d0cc4, &FireWood::leave_);
BOTW_EXPORT(0x021d0aa8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d04d8u>);
BOTW_EXPORT(0x021d181c, &FireWood::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
