// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCompareGameDataInt.h"

namespace uking::query {

void CompareGameDataInt::loadParams() {
    getDynamicParam(&mGameDataIntName_A, "GameDataIntName_A");
    getDynamicParam(&mOperator, "Operator");
    getDynamicParam(&mGameDataIntName_B, "GameDataIntName_B");
}

void CompareGameDataInt::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "GameDataIntName_A");
    loadString(arg.param_accessor, "Operator");
    loadString(arg.param_accessor, "GameDataIntName_B");
}

BOTW_EXPORT_OVERLOAD(0x02a822c4, void (CompareGameDataInt::*)(const evfl::QueryArg&),
                     &CompareGameDataInt::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8236c, void (CompareGameDataInt::*)(), &CompareGameDataInt::loadParams);

} // namespace uking::query
