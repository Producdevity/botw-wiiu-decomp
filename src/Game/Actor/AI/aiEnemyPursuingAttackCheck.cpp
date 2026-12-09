// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyPursuingAttackCheck.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool EnemyPursuingAttackCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bdd8u, 0x1048bdd4u, 0x100ef5b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ef5a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ef598u>>(type);
}

void EnemyPursuingAttackCheck::leave_() {}

void EnemyPursuingAttackCheck::loadParams_() {
    getStaticParam(&mPursuingAttackInterval_s, "PursuingAttackInterval");
    getStaticParam(&mPursuingAttackIntervalRand_s, "PursuingAttackIntervalRand");
    getStaticParam(&mPursuingAttackStartAng_s, "PursuingAttackStartAng");
    getStaticParam(&mAttackAng_s, "AttackAng");
}

bool EnemyPursuingAttackCheck::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025d55f8, &EnemyPursuingAttackCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025d46e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025d51a8, &EnemyPursuingAttackCheck::leave_);
BOTW_EXPORT(0x025d51ac, &EnemyPursuingAttackCheck::loadParams_);

BOTW_EXPORT(0x025d56b4, &EnemyPursuingAttackCheck::isChangeable);

} // namespace uking::ai
