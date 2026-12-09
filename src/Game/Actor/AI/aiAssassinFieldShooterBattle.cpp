#include "Game/Actor/AI/aiAssassinFieldShooterBattle.h"

namespace uking::ai {

bool AssassinFieldShooterBattle::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02501e3cu, this, heap);
}

void AssassinFieldShooterBattle::leave_() { botw::abi::call<void>(0x025029c4u, this); }

bool AssassinFieldShooterBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b478u, 0x1048b47cu, 0x100cf8e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b470u, 0x1048b474u, 0x100cf8d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cf8c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cf8b8u>>(type);
}

void AssassinFieldShooterBattle::loadParams_() { botw::abi::call<void>(0x025029c8u, this); }

BOTW_EXPORT(0x024f8b54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02501de8u>);
BOTW_EXPORT(0x024f8ba8, &AssassinFieldShooterBattle::init_);
BOTW_EXPORT(0x024f8d50, &AssassinFieldShooterBattle::leave_);
BOTW_EXPORT(0x024f9154, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f9190, &aiPostLeave);
BOTW_EXPORT(0x024f919c, &AssassinFieldShooterBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024f8d54, &AssassinFieldShooterBattle::loadParams_);

} // namespace uking::ai
