#include "Game/Actor/AI/aiDynTgBreathAttackEnemyBattle.h"

namespace uking::ai {

bool DynTgBreathAttackEnemyBattle::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0252e008u, this, heap);
}

void DynTgBreathAttackEnemyBattle::leave_() { botw::abi::call<void>(0x0252e820u, this); }

bool DynTgBreathAttackEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bbe8u, 0x1048bbecu, 0x100e6f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b6fcu, 0x1048b700u, 0x100e6f5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e6f4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e6f3cu>>(type);
}

BOTW_EXPORT(0x0258c3f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0252dfa4u>);
BOTW_EXPORT(0x0258c448, &DynTgBreathAttackEnemyBattle::init_);
BOTW_EXPORT(0x0258c454, &DynTgBreathAttackEnemyBattle::leave_);
BOTW_EXPORT(0x0258c824, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0258c860, &aiPostLeave);
BOTW_EXPORT(0x0258c878, &DynTgBreathAttackEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
