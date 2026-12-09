// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSetVisibleWeapon.h"

namespace uking::action {

void PlayerSetVisibleWeapon::loadParams_() { getDynamicParam(&mSetVisible_d, "SetVisible"); }

BOTW_EXPORT(0x02ccb3a8, &PlayerSetVisibleWeapon::loadParams_);

} // namespace uking::action
