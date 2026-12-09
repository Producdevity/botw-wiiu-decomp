// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyPermitAttackSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool EnemyPermitAttackSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bdc4u, 0x1048bdc8u, 0x100ef198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ef188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ef178u>>(type);
}

bool EnemyPermitAttackSelect::init_(sead::Heap* heap) { return true; }

void EnemyPermitAttackSelect::leave_() {}

void EnemyPermitAttackSelect::loadParams_() {
    getStaticParam(&mIsIgnoreEnemyMgr_s, "IsIgnoreEnemyMgr");
}

bool EnemyPermitAttackSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyPermitAttackSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x025d3b70, &EnemyPermitAttackSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025d359c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025d35f0, &EnemyPermitAttackSelect::init_);
BOTW_EXPORT(0x025d3888, &EnemyPermitAttackSelect::leave_);
BOTW_EXPORT(0x025d388c, &EnemyPermitAttackSelect::loadParams_);

BOTW_EXPORT(0x025d3530, (&constructAiZero<EnemyPermitAttackSelect, kAiCtor, 0x100ef254u>));
BOTW_EXPORT(0x025d3c2c, &EnemyPermitAttackSelect::isFinished);
BOTW_EXPORT(0x025d3c90, &EnemyPermitAttackSelect::isFailed);

} // namespace uking::ai
