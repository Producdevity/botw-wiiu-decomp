// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasCookResultInPorch.h"

namespace uking::query {

s32 HasCookResultInPorch::doQuery() {
#if BOTW_GUEST_LAYOUT
    s32 count = 0;
    if (botw::abi::call<s32>(0x02a8ab8cu, this) != 0) {
        count = botw::abi::call<s32>(0x0307cdecu, &mPorchItemName);
    } else {
        const s32 effect = botw::abi::call<s32>(0x02a8ac6cu, this);
        count = botw::abi::call<s32>(0x0307cdc0u, &mPorchItemName, effect);
    }
    const s32 target = static_cast<s32>(*mCount);
    if (target < count)
        return 2;
    if (target > count)
        return 0;
    return 1;
#else
    return 0;
#endif
}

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

BOTW_EXPORT(0x02a8b3d0, &HasCookResultInPorch::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a8b45c, void (HasCookResultInPorch::*)(const evfl::QueryArg&),
                     &HasCookResultInPorch::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8b504, void (HasCookResultInPorch::*)(),
                     &HasCookResultInPorch::loadParams);

} // namespace uking::query
