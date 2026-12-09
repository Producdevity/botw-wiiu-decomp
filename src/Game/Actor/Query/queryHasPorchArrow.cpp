// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasPorchArrow.h"

namespace uking::query {

void HasPorchArrow::loadParams() { getDynamicParam(&mCheckNum, "CheckNum"); }

void HasPorchArrow::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckNum");
}

BOTW_EXPORT_OVERLOAD(0x02a8d34c, void (HasPorchArrow::*)(const evfl::QueryArg&),
                     &HasPorchArrow::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8d390, void (HasPorchArrow::*)(), &HasPorchArrow::loadParams);

} // namespace uking::query
