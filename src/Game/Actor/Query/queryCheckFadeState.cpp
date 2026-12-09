// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckFadeState.h"

namespace uking::query {

void CheckFadeState::loadParams() {
    getDynamicParam(&mFadeType, "FadeType");
    getDynamicParam(&mState, "State");
}

void CheckFadeState::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "FadeType");
    loadInt(arg.param_accessor, "State");
}

BOTW_EXPORT_OVERLOAD(0x02a5d38c, void (CheckFadeState::*)(const evfl::QueryArg&),
                     &CheckFadeState::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5d414, void (CheckFadeState::*)(), &CheckFadeState::loadParams);

} // namespace uking::query
