// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckExtraLifeOfPlayer.h"

namespace uking::query {

void CheckExtraLifeOfPlayer::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void CheckExtraLifeOfPlayer::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT_OVERLOAD(0x02a5c5b4, void (CheckExtraLifeOfPlayer::*)(const evfl::QueryArg&),
                     &CheckExtraLifeOfPlayer::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5c5f8, void (CheckExtraLifeOfPlayer::*)(),
                     &CheckExtraLifeOfPlayer::loadParams);

} // namespace uking::query
