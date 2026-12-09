#include "Game/Actor/AI/aiEnemyChemTargetAction.h"

namespace uking::ai {

bool EnemyChemTargetAction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025f7c20u, this, heap);
}

void EnemyChemTargetAction::leave_() { botw::abi::call<void>(0x025f81d4u, this); }

bool EnemyChemTargetAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc74u, 0x1048bc70u, 0x100e9238u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc6cu, 0x1048bc68u, 0x100e9228u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e9218u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e9208u>>(type);
}

BOTW_EXPORT(0x0259d694, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0259d6e8, &EnemyChemTargetAction::init_);
BOTW_EXPORT(0x0259d6f4, &EnemyChemTargetAction::leave_);
BOTW_EXPORT(0x0259dd90, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0259ddcc, &aiPostLeave);
BOTW_EXPORT(0x0259ddd8, &EnemyChemTargetAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0259d628, (&constructAiZero<EnemyChemTargetAction, 0x025f7b90u, 0x100e9284u, 0x4u>));

} // namespace uking::ai
