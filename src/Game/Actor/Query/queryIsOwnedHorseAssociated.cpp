// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsOwnedHorseAssociated.h"

namespace uking::query {

void IsOwnedHorseAssociated::loadParams() { getDynamicParam(&mIsRidden, "IsRidden"); }

void IsOwnedHorseAssociated::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "IsRidden");
}

BOTW_EXPORT_OVERLOAD(0x02a9e08c, void (IsOwnedHorseAssociated::*)(const evfl::QueryArg&),
                     &IsOwnedHorseAssociated::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a9e0d0, void (IsOwnedHorseAssociated::*)(),
                     &IsOwnedHorseAssociated::loadParams);

} // namespace uking::query
