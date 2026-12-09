// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckEatActor.h"

namespace uking::query {

void CheckEatActor::loadParams() {
    getDynamicParam(&mActorName, "ActorName");
    getAITreeVariable(&mPrevEatActorName, "PrevEatActorName");
}

void CheckEatActor::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "ActorName");
}

BOTW_EXPORT_OVERLOAD(0x02a55cd0, void (CheckEatActor::*)(const evfl::QueryArg&),
                     &CheckEatActor::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a55d14, void (CheckEatActor::*)(), &CheckEatActor::loadParams);

} // namespace uking::query
