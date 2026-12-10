// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDistanceFromPlayer.h"

namespace uking::query {

s32 CheckDistanceFromPlayer::doQuery() {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(botw::abi::call<u32>(0x02a52544u, this, static_cast<f32>(*mBorder)) ^
                            1u);
#else
    return 0;
#endif
}

void CheckDistanceFromPlayer::loadParams() { getDynamicParam(&mBorder, "Border"); }

void CheckDistanceFromPlayer::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "Border");
}

BOTW_EXPORT(0x02a526c0, &CheckDistanceFromPlayer::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a526ec, void (CheckDistanceFromPlayer::*)(const evfl::QueryArg&),
                     &CheckDistanceFromPlayer::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a52730, void (CheckDistanceFromPlayer::*)(),
                     &CheckDistanceFromPlayer::loadParams);

} // namespace uking::query
