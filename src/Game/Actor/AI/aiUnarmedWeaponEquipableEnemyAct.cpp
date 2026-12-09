#include "Game/Actor/AI/aiUnarmedWeaponEquipableEnemyAct.h"

namespace uking::ai {

bool UnarmedWeaponEquipableEnemyAct::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0277e8e0u, this, heap);
}

void UnarmedWeaponEquipableEnemyAct::leave_() { botw::abi::call<void>(0x025ebc4cu, this); }

void UnarmedWeaponEquipableEnemyAct::loadParams_() { botw::abi::call<void>(0x025ebd64u, this); }

BOTW_EXPORT(0x0294aa84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025e9764u>);
BOTW_EXPORT(0x0294aad8, &UnarmedWeaponEquipableEnemyAct::init_);
BOTW_EXPORT(0x0294abd4, &UnarmedWeaponEquipableEnemyAct::leave_);
BOTW_EXPORT(0x0294ae28, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0294ae64, &aiPostLeave);

BOTW_EXPORT(0x0294abd8, &UnarmedWeaponEquipableEnemyAct::loadParams_);

} // namespace uking::ai
