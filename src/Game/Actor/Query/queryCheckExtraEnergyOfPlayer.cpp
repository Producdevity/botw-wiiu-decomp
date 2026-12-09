// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckExtraEnergyOfPlayer.h"

namespace uking::query {

void CheckExtraEnergyOfPlayer::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void CheckExtraEnergyOfPlayer::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT_OVERLOAD(0x02a5b98c, void (CheckExtraEnergyOfPlayer::*)(const evfl::QueryArg&),
                     &CheckExtraEnergyOfPlayer::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5b9d0, void (CheckExtraEnergyOfPlayer::*)(),
                     &CheckExtraEnergyOfPlayer::loadParams);

} // namespace uking::query
