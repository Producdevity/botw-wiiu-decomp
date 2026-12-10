// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreeFallEx.h"

namespace uking::action {

void FlyingCharacterFreeFallEx::loadParams_() {
    botw::abi::call<void>(0x021d7ec8u, this); // base::loadParams_
    getStaticParam(&mGravityScaleRate_s, "GravityScaleRate");
}

bool FlyingCharacterFreeFallEx::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886ccu, 0x104886d0u, 0x100484b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104886bcu, 0x104886c0u, 0x100484a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x10048490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10048480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10048470u>>(type);
}

bool FlyingCharacterFreeFallEx::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d7df0u, this, heap);
}
void FlyingCharacterFreeFallEx::calc_() { botw::abi::tail_call<void>(0x021d7e44u, this); }

BOTW_EXPORT(0x021d9144, &FlyingCharacterFreeFallEx::init_);
BOTW_EXPORT(0x021d9198, &FlyingCharacterFreeFallEx::calc_);
BOTW_EXPORT(0x021d91e0, &FlyingCharacterFreeFallEx::loadParams_);

BOTW_EXPORT(0x021d90f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d7d9cu>);
BOTW_EXPORT(0x021d9318, &FlyingCharacterFreeFallEx::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
