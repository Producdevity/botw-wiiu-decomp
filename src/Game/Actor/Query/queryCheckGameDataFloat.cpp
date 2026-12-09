// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckGameDataFloat.h"

namespace uking::query {

void CheckGameDataFloat::loadParams() {
    getDynamicParam(&mValue, "Value");
    getDynamicParam(&mGameDataFloatName, "GameDataFloatName");
    getDynamicParam(&mOperator, "Operator");
}

void CheckGameDataFloat::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "Value");
    loadString(arg.param_accessor, "GameDataFloatName");
    loadString(arg.param_accessor, "Operator");
}

BOTW_EXPORT_OVERLOAD(0x02a5f4c4, void (CheckGameDataFloat::*)(const evfl::QueryArg&),
                     &CheckGameDataFloat::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5f56c, void (CheckGameDataFloat::*)(), &CheckGameDataFloat::loadParams);

} // namespace uking::query
