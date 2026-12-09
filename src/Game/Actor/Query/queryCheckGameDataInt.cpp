// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckGameDataInt.h"

namespace uking::query {

void CheckGameDataInt::loadParams() {
    getDynamicParam(&mValue, "Value");
    getDynamicParam(&mGameDataIntName, "GameDataIntName");
    getDynamicParam(&mOperator, "Operator");
}

void CheckGameDataInt::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Value");
    loadString(arg.param_accessor, "GameDataIntName");
    loadString(arg.param_accessor, "Operator");
}

BOTW_EXPORT_OVERLOAD(0x02a60584, void (CheckGameDataInt::*)(const evfl::QueryArg&),
                     &CheckGameDataInt::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a6062c, void (CheckGameDataInt::*)(), &CheckGameDataInt::loadParams);

} // namespace uking::query
