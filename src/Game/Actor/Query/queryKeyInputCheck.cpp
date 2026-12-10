// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryKeyInputCheck.h"

namespace uking::query {

void KeyInputCheck::loadParams() { getDynamicParam(&mValidInput, "ValidInput"); }

void KeyInputCheck::loadParams(const evfl::QueryArg& arg) {
    const auto* accessor = &arg.param_accessor;
    if (!accessor)
        return;
    loadInt(*accessor, "ValidInput");
    switch (static_cast<u32>(static_cast<s32>(*mValidInput))) {
    case 0:
        mButtonMask = 0x623bu;
        mInputType = 0u;
        break;
    case 1:
        mButtonMask = 0u;
        mInputType = 1u;
        break;
    case 2:
        mButtonMask = 1u;
        mInputType = 0u;
        break;
    case 3:
        mButtonMask = 1u;
        mInputType = 1u;
        break;
    default:
        mButtonMask = 0x0fffffffu;
        mInputType = 0u;
        break;
    }
}

BOTW_EXPORT_OVERLOAD(0x02aa4b44, void (KeyInputCheck::*)(const evfl::QueryArg&),
                     &KeyInputCheck::loadParams);
BOTW_EXPORT_OVERLOAD(0x02aa4c14, void (KeyInputCheck::*)(), &KeyInputCheck::loadParams);

} // namespace uking::query
