// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckGameDataInt.h"

namespace uking::query {

void CheckGameDataInt::loadParams() {
    getDynamicParam(&mValue, "Value");
    getDynamicParam(&mGameDataIntName, "GameDataIntName");
    getDynamicParam(&mOperator, "Operator");
}

BOTW_EXPORT_OVERLOAD(0x02a6062c, void (CheckGameDataInt::*)(), &CheckGameDataInt::loadParams);

} // namespace uking::query
