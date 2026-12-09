// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeaponEquipEnemyWakeUp.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WeaponEquipEnemyWakeUp::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mWeaponGetRange_s, "WeaponGetRange");
}

bool WeaponEquipEnemyWakeUp::init_(sead::Heap* heap) { return true; }

bool WeaponEquipEnemyWakeUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e240u, 0x1048e23cu, 0x10170e28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10170e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10170e08u>>(type);
}

BOTW_EXPORT(0x029702c4, &WeaponEquipEnemyWakeUp::loadParams_);

BOTW_EXPORT(0x0296fa60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0296fab4, &WeaponEquipEnemyWakeUp::init_);
BOTW_EXPORT(0x02970720, &WeaponEquipEnemyWakeUp::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0296f9d4, (&constructAiZero<WeaponEquipEnemyWakeUp, kAiCtor, 0x10170f2cu>));

} // namespace uking::ai
