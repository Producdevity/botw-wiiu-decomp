// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCompareGameDataFloat.h"

namespace uking::query {

void CompareGameDataFloat::loadParams() {
    getDynamicParam(&mGameDataFloatName_A, "GameDataFloatName_A");
    getDynamicParam(&mOperator, "Operator");
    getDynamicParam(&mGameDataFloatName_B, "GameDataFloatName_B");
}

void CompareGameDataFloat::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "GameDataFloatName_A");
    loadString(arg.param_accessor, "Operator");
    loadString(arg.param_accessor, "GameDataFloatName_B");
}

BOTW_EXPORT_OVERLOAD(0x02a811b4, void (CompareGameDataFloat::*)(const evfl::QueryArg&),
                     &CompareGameDataFloat::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8125c, void (CompareGameDataFloat::*)(),
                     &CompareGameDataFloat::loadParams);

} // namespace uking::query
