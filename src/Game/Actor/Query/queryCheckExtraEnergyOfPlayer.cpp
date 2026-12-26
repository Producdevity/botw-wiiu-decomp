// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckExtraEnergyOfPlayer.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::query {

void CheckExtraEnergyOfPlayer::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void CheckExtraEnergyOfPlayer::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

s32 CheckExtraEnergyOfPlayer::doQuery() {
    constexpr s32 kEnergyPerWheel = 200;
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    if (!player.hasProc())
        return 0;
    const auto extra_energy = botw::abi::call<s32>(0x02d3dc30u, player.ptr());
    const s32 num_wheels =
        extra_energy / kEnergyPerWheel + (extra_energy % kEnergyPerWheel > 0 ? 1 : 0);
    if (num_wheels < *mThreshold)
        return 0;
    return num_wheels > *mThreshold ? 2 : 1;
}

BOTW_EXPORT_OVERLOAD(0x02a5b98c, void (CheckExtraEnergyOfPlayer::*)(const evfl::QueryArg&),
                     &CheckExtraEnergyOfPlayer::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5b9d0, void (CheckExtraEnergyOfPlayer::*)(),
                     &CheckExtraEnergyOfPlayer::loadParams);
BOTW_EXPORT(0x02a5b89c, &CheckExtraEnergyOfPlayer::doQuery);

} // namespace uking::query
