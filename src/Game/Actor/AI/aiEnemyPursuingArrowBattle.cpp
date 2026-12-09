// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyPursuingArrowBattle.h"

namespace uking::ai {

bool EnemyPursuingArrowBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bdccu, 0x1048bdd0u, 0x100ef3c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b668u, 0x1048b664u, 0x100ef3b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ef378u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ef368u>>(type);
}

void EnemyPursuingArrowBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x025192d8u, this, params);
}

void EnemyPursuingArrowBattle::loadParams_() {
    botw::abi::call<void>(0x02518cd4u, this); // uking::ai::BokoblinArrowBattle::loadParams_
    getStaticParam(&mPursuingAttackInterval_s, "PursuingAttackInterval");
    getStaticParam(&mPursuingAttackIntervalRand_s, "PursuingAttackIntervalRand");
    getStaticParam(&mPursuingAttackStartDist_s, "PursuingAttackStartDist");
    getStaticParam(&mPursuingAttackStartAng_s, "PursuingAttackStartAng");
}

BOTW_EXPORT(0x025d4520, &EnemyPursuingArrowBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025d3e40, &EnemyPursuingArrowBattle::enter_);
BOTW_EXPORT(0x025d4268, &EnemyPursuingArrowBattle::loadParams_);

} // namespace uking::ai
