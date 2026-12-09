// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckFlag.h"

namespace uking::query {

void CheckFlag::loadParams() { getDynamicParam(&mFlagName, "FlagName"); }

BOTW_EXPORT_OVERLOAD(0x02a5e6ac, void (CheckFlag::*)(), &CheckFlag::loadParams);

} // namespace uking::query
