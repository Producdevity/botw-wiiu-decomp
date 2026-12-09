// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeWeaponEquipState.h"

namespace uking::action {

void ChangeWeaponEquipState::loadParams_() { getDynamicParam(&mEquipState_d, "EquipState"); }

BOTW_EXPORT(0x0213d134, &ChangeWeaponEquipState::loadParams_);

} // namespace uking::action
