// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasCookResultInPorch.h"

namespace uking::query {

void HasCookResultInPorch::loadParams() {
    getDynamicParam(&mCount, "Count");
    getDynamicParam(&mPorchItemName, "PorchItemName");
    getDynamicParam(&mCookEffectType, "CookEffectType");
}

void HasCookResultInPorch::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
    loadString(arg.param_accessor, "PorchItemName");
    loadString(arg.param_accessor, "CookEffectType");
}

BOTW_EXPORT_OVERLOAD(0x02a8b45c, void (HasCookResultInPorch::*)(const evfl::QueryArg&),
                     &HasCookResultInPorch::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8b504, void (HasCookResultInPorch::*)(),
                     &HasCookResultInPorch::loadParams);

} // namespace uking::query
