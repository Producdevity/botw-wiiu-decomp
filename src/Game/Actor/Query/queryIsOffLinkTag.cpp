// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsOffLinkTag.h"

namespace uking::query {

s32 IsOffLinkTag::doQuery() {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(botw::abi::call<u32>(0x0339a0d0u, static_cast<void*>(mActor)) ^ 1u);
#else
    return 0;
#endif
}

void IsOffLinkTag::loadParams() { getDynamicParam(&mSignalType, "SignalType"); }

void IsOffLinkTag::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "SignalType");
}

BOTW_EXPORT(0x02a9bcd0, &IsOffLinkTag::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a9bcf8, void (IsOffLinkTag::*)(const evfl::QueryArg&),
                     &IsOffLinkTag::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a9bd3c, void (IsOffLinkTag::*)(), &IsOffLinkTag::loadParams);

} // namespace uking::query
