#include "Game/Actor/AI/aiEnemyNoticeFearfulTarget.h"

namespace uking::ai {

bool EnemyNoticeFearfulTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025d18dcu, this, heap);
}

void EnemyNoticeFearfulTarget::leave_() { botw::abi::call<void>(0x025d2814u, this); }

bool EnemyNoticeFearfulTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd94u, 0x1048bd98u, 0x100ee584u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd84u, 0x1048bd88u, 0x100ee574u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ee564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ee554u>>(type);
}

void EnemyNoticeFearfulTarget::loadParams_() { botw::abi::call<void>(0x025d2818u, this); }

BOTW_EXPORT(0x025ce2b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025d176cu>);
BOTW_EXPORT(0x025ce308, &EnemyNoticeFearfulTarget::init_);
BOTW_EXPORT(0x025ce314, &EnemyNoticeFearfulTarget::leave_);
BOTW_EXPORT(0x025ce430, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025ce46c, &aiPostLeave);
BOTW_EXPORT(0x025ce478, &EnemyNoticeFearfulTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x025ce318, &EnemyNoticeFearfulTarget::loadParams_);

} // namespace uking::ai
