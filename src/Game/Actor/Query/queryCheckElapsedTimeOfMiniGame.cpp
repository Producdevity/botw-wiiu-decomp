// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckElapsedTimeOfMiniGame.h"

namespace uking::query {

s32 CheckElapsedTimeOfMiniGame::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* mgr = static_cast<void*>(*botw::guest_to_host<const gptr<void>>(0x1046d6c8u));
    if (!mgr)
        return 0;
    const s32 ms_min = botw::abi::call<s32>(0x032bd7f4u, mgr);
    const s32 mins = (ms_min / 1000) / 60;
    const s32 ms_sec = botw::abi::call<s32>(0x032bd7f4u, mgr);
    const s32 secs = (ms_sec / 1000) % 60;
    const s32 elapsed = mins * 60 + secs;
    return elapsed >= static_cast<s32>(*mThreshold) ? 1 : 0;
#else
    return 0;
#endif
}

void CheckElapsedTimeOfMiniGame::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void CheckElapsedTimeOfMiniGame::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT(0x02a56590, &CheckElapsedTimeOfMiniGame::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a5666c, void (CheckElapsedTimeOfMiniGame::*)(const evfl::QueryArg&),
                     &CheckElapsedTimeOfMiniGame::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a566b0, void (CheckElapsedTimeOfMiniGame::*)(),
                     &CheckElapsedTimeOfMiniGame::loadParams);

} // namespace uking::query
