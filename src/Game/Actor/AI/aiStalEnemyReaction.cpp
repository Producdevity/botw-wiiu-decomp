#include "Game/Actor/AI/aiStalEnemyReaction.h"

namespace uking::ai {

void StalEnemyReaction::leave_() { botw::abi::call<void>(0x025a1dd8u, this); }

bool StalEnemyReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc30u, 0x1048dc34u, 0x1015d378u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x1015d368u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015d358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015d348u>>(type);
}

void StalEnemyReaction::loadParams_() { botw::abi::call<void>(0x025a1c34u, this); }

BOTW_EXPORT(0x028efc2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028efd3c, &StalEnemyReaction::leave_);
BOTW_EXPORT(0x028f0160, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f019c, &aiPostLeave);
BOTW_EXPORT(0x028f01b0, &StalEnemyReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028efbc8, (&constructAiZero<StalEnemyReaction, 0x025a0360u, 0x1015d414u, 0x0u>));
BOTW_EXPORT(0x028efd40, &StalEnemyReaction::loadParams_);

} // namespace uking::ai
