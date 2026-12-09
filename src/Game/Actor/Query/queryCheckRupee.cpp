// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckRupee.h"

namespace uking::query {

void CheckRupee::loadParams() { getDynamicParam(&mValue, "Value"); }

BOTW_EXPORT_OVERLOAD(0x02a7729c, void (CheckRupee::*)(), &CheckRupee::loadParams);

} // namespace uking::query
