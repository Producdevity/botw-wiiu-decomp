// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckSelectPicture.h"

namespace uking::query {

void CheckSelectPicture::loadParams() { getDynamicParam(&mActorName, "ActorName"); }

void CheckSelectPicture::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "ActorName");
}

BOTW_EXPORT_OVERLOAD(0x02a77b28, void (CheckSelectPicture::*)(const evfl::QueryArg&),
                     &CheckSelectPicture::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a77b6c, void (CheckSelectPicture::*)(), &CheckSelectPicture::loadParams);

} // namespace uking::query
