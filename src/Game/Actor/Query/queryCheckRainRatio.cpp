// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckRainRatio.h"

namespace uking::query {

void CheckRainRatio::loadParams() { getDynamicParam(&mRainRatio, "RainRatio"); }

void CheckRainRatio::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "RainRatio");
}

BOTW_EXPORT_OVERLOAD(0x02a74b04, void (CheckRainRatio::*)(const evfl::QueryArg&),
                     &CheckRainRatio::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a74b48, void (CheckRainRatio::*)(), &CheckRainRatio::loadParams);

} // namespace uking::query
