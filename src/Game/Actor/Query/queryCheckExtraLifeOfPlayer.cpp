// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckExtraLifeOfPlayer.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::query {

void CheckExtraLifeOfPlayer::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void CheckExtraLifeOfPlayer::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

s32 CheckExtraLifeOfPlayer::doQuery() {
    constexpr u32 kGetExtraLife = 0x02d3dd34u;
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    if (!player.hasProc())
        return 0;
    if (botw::abi::call<s32>(kGetExtraLife, player.ptr()) > *mThreshold)
        return 2;
    return botw::abi::call<s32>(kGetExtraLife, player.ptr()) < *mThreshold ? 0 : 1;
}

BOTW_EXPORT_OVERLOAD(0x02a5c5b4, void (CheckExtraLifeOfPlayer::*)(const evfl::QueryArg&),
                     &CheckExtraLifeOfPlayer::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5c5f8, void (CheckExtraLifeOfPlayer::*)(),
                     &CheckExtraLifeOfPlayer::loadParams);
BOTW_EXPORT(0x02a5c4e0, &CheckExtraLifeOfPlayer::doQuery);

} // namespace uking::query
