#include "Game/Actor/AI/aiEquipShieldEnemySearchWeapon.h"

namespace uking::ai {

void EquipShieldEnemySearchWeapon::leave_() { botw::abi::call<void>(0x025ebc4cu, this); }

void EquipShieldEnemySearchWeapon::loadParams_() { botw::abi::call<void>(0x025ebd64u, this); }

BOTW_EXPORT(0x02604fd8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025e9764u>);
BOTW_EXPORT(0x026051f4, &EquipShieldEnemySearchWeapon::leave_);
BOTW_EXPORT(0x026056a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026056e4, &aiPostLeave);

BOTW_EXPORT(0x026051f8, &EquipShieldEnemySearchWeapon::loadParams_);

} // namespace uking::ai
