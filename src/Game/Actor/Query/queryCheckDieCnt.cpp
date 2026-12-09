// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDieCnt.h"

namespace uking::query {

void CheckDieCnt::loadParams() {
    getDynamicParam(&mCount, "Count");
    getDynamicParam(&mActorName, "ActorName");
}

BOTW_EXPORT_OVERLOAD(0x02a50d38, void (CheckDieCnt::*)(), &CheckDieCnt::loadParams);

} // namespace uking::query
