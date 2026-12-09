// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyChangeWeapon.h"

namespace uking::action {

void EnemyChangeWeapon::loadParams_() {
    getAITreeVariable(&mEquipWeaponBufIndex_a, "EquipWeaponBufIndex");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool EnemyChangeWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488160u, 0x10488164u, 0x10038c04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10038bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10038be4u>>(type);
}

BOTW_EXPORT(0x021838e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021846ac, &EnemyChangeWeapon::loadParams_);
BOTW_EXPORT(0x021849e8, &EnemyChangeWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
