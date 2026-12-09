// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckAreaTransition.h"

namespace uking::query {

void CheckAreaTransition::loadParams() {
    callParamLookup(&mCheckDistFront, 0x0314b194u, "CheckDistFront");
    getDynamicParam(&mCurrentAreaNo, "CurrentAreaNo");
    getDynamicParam(&mPostAreaNo, "PostAreaNo");
}

void CheckAreaTransition::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CurrentAreaNo");
    loadInt(arg.param_accessor, "PostAreaNo");
}

BOTW_EXPORT_OVERLOAD(0x02a4bde4, void (CheckAreaTransition::*)(const evfl::QueryArg&),
                     &CheckAreaTransition::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4be6c, void (CheckAreaTransition::*)(), &CheckAreaTransition::loadParams);

} // namespace uking::query
