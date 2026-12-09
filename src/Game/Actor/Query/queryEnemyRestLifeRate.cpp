// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryEnemyRestLifeRate.h"

namespace uking::query {

void EnemyRestLifeRate::loadParams() { getDynamicParam(&mCheckRate, "CheckRate"); }

void EnemyRestLifeRate::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "CheckRate");
}

BOTW_EXPORT_OVERLOAD(0x02a88794, void (EnemyRestLifeRate::*)(const evfl::QueryArg&),
                     &EnemyRestLifeRate::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a887d8, void (EnemyRestLifeRate::*)(), &EnemyRestLifeRate::loadParams);

} // namespace uking::query
