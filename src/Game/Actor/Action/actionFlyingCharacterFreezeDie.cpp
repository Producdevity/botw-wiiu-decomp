// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreezeDie.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FlyingCharacterFreezeDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886dcu, 0x104886e0u, 0x10048830u>,
        sead::RuntimeTypeInfo::TypeNode<0x104886d4u, 0x104886d8u, 0x10048820u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x10048810u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10048800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100487f0u>>(type);
}

bool FlyingCharacterFreezeDie::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d94f0u, this, heap);
}
void FlyingCharacterFreezeDie::calc_() { botw::abi::tail_call<void>(0x021d95bcu, this); }
void FlyingCharacterFreezeDie::loadParams_() { botw::abi::tail_call<void>(0x021d964cu, this); }

BOTW_EXPORT(0x021d9cfc, &FlyingCharacterFreezeDie::init_);
BOTW_EXPORT(0x021d9e00, &FlyingCharacterFreezeDie::calc_);
BOTW_EXPORT(0x021d9f10, &FlyingCharacterFreezeDie::loadParams_);
BOTW_EXPORT(0x021d9ca8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d81a8u>);
BOTW_EXPORT(0x021da05c, &FlyingCharacterFreezeDie::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021d9c44,
            &constructActionWithPad<FlyingCharacterFreezeDie, 0x10048880u, 0x021d9458u, 0x50u>);

} // namespace uking::action
