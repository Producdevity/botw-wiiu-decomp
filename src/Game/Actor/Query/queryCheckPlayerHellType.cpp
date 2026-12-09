// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerHellType.h"

namespace uking::query {

void CheckPlayerHellType::loadParams() { getDynamicParam(&mPlayerHellType, "PlayerHellType"); }

void CheckPlayerHellType::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "PlayerHellType");
}

BOTW_EXPORT_OVERLOAD(0x02a6dfa4, void (CheckPlayerHellType::*)(const evfl::QueryArg&),
                     &CheckPlayerHellType::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a6dfe8, void (CheckPlayerHellType::*)(), &CheckPlayerHellType::loadParams);

} // namespace uking::query
