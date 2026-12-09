// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsOffLinkTag.h"

namespace uking::query {

void IsOffLinkTag::loadParams() { getDynamicParam(&mSignalType, "SignalType"); }

void IsOffLinkTag::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "SignalType");
}

BOTW_EXPORT_OVERLOAD(0x02a9bcf8, void (IsOffLinkTag::*)(const evfl::QueryArg&),
                     &IsOffLinkTag::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a9bd3c, void (IsOffLinkTag::*)(), &IsOffLinkTag::loadParams);

} // namespace uking::query
