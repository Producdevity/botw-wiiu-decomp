// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossThunderAppear.h"

namespace uking::action {

void LastBossThunderAppear::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAppearTime_s, "AppearTime");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
}

bool LastBossThunderAppear::init_(sead::Heap* heap) { return true; }

bool LastBossThunderAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048993cu, 0x10489940u, 0x10078b50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078b30u>>(type);
}

BOTW_EXPORT(0x022e0658, &LastBossThunderAppear::loadParams_);

BOTW_EXPORT(0x022e01d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022e0228, &LastBossThunderAppear::init_);
BOTW_EXPORT(0x022e082c, &LastBossThunderAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
