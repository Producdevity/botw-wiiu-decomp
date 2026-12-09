// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerState.h"

namespace uking::query {

void CheckPlayerState::loadParams() { getDynamicParam(&mPlayerState, "PlayerState"); }

void CheckPlayerState::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "PlayerState");
}

BOTW_EXPORT_OVERLOAD(0x02a71694, void (CheckPlayerState::*)(const evfl::QueryArg&),
                     &CheckPlayerState::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a716d8, void (CheckPlayerState::*)(), &CheckPlayerState::loadParams);

} // namespace uking::query
