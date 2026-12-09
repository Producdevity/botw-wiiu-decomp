#include "Game/Actor/AI/aiEnemyNoticeFearfulLastAttacker.h"

namespace uking::ai {

bool EnemyNoticeFearfulLastAttacker::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025d18dcu, this, heap);
}

void EnemyNoticeFearfulLastAttacker::leave_() { botw::abi::call<void>(0x025d2814u, this); }

bool EnemyNoticeFearfulLastAttacker::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd8cu, 0x1048bd90u, 0x100ee3d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd84u, 0x1048bd88u, 0x100ee3b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ee3a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ee398u>>(type);
}

void EnemyNoticeFearfulLastAttacker::loadParams_() { botw::abi::call<void>(0x025d2818u, this); }

BOTW_EXPORT(0x025cdd48, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025d176cu>);
BOTW_EXPORT(0x025cde84, &EnemyNoticeFearfulLastAttacker::init_);
BOTW_EXPORT(0x025cde90, &EnemyNoticeFearfulLastAttacker::leave_);
BOTW_EXPORT(0x025ce10c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025ce148, &aiPostLeave);
BOTW_EXPORT(0x025ce154, &EnemyNoticeFearfulLastAttacker::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x025cde94, &EnemyNoticeFearfulLastAttacker::loadParams_);

} // namespace uking::ai
