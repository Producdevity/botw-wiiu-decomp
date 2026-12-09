// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutTurn.h"

namespace uking::action {

void PlayerCutTurn::loadParams_() {
    getStaticParam(&mAttackRatioNSword_s, "AttackRatioNSword");
    getStaticParam(&mAttackRatioLSword_s, "AttackRatioLSword");
    getStaticParam(&mAttackRatioSpear_s, "AttackRatioSpear");
    getStaticParam(&mEnergyAttack_s, "EnergyAttack");
    getStaticParam(&mEnergyChargeStart_s, "EnergyChargeStart");
    getStaticParam(&mRangeDiam_s, "RangeDiam");
    getStaticParam(&mRangeDiamAdd_s, "RangeDiamAdd");
    getStaticParam(&mMaxChargeLvNSword_s, "MaxChargeLvNSword");
    getStaticParam(&mRangeDiamAddNSword_s, "RangeDiamAddNSword");
}

bool PlayerCutTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fea8u, 0x10490f24u, 0x101cb2a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cb298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cb220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cb210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cb200u>>(type);
}

BOTW_EXPORT(0x02c75328, &PlayerCutTurn::loadParams_);

BOTW_EXPORT(0x02c75910, &PlayerCutTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c75a50, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
