#include "Game/Actor/AI/aiGelEnemyReaction.h"

namespace uking::ai {

bool GelEnemyReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1a8u, 0x1048c1acu, 0x100ffaa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x100ffa90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ffa80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ffa70u>>(type);
}

void GelEnemyReaction::loadParams_() { botw::abi::call<void>(0x025a1c34u, this); }

BOTW_EXPORT(0x0264ccc0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0264d4ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0264d4e8, &aiPostLeave);
BOTW_EXPORT(0x0264d4f4, &GelEnemyReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0264cc5c, (&constructAiZero<GelEnemyReaction, 0x025a0360u, 0x100ffb50u, 0x0u>));
BOTW_EXPORT(0x0264d1c0, &GelEnemyReaction::loadParams_);

} // namespace uking::ai
