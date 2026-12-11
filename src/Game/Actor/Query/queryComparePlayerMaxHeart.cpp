// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryComparePlayerMaxHeart.h"

namespace uking::query {

s32 ComparePlayerMaxHeart::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463f38u);
    if (!mgr)
        return 0;
    const u32 max_life = botw::abi::call<u32>(0x02d49994u, botw::guest_to_host<void>(mgr));
    return static_cast<s32>(max_life >> 2) >= static_cast<s32>(*mThreshold) ? 1 : 0;
#else
    return 0;
#endif
}

void ComparePlayerMaxHeart::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void ComparePlayerMaxHeart::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT(0x02a84ed4, &ComparePlayerMaxHeart::doQuery);

BOTW_EXPORT_OVERLOAD(0x02a84f40, void (ComparePlayerMaxHeart::*)(const evfl::QueryArg&),
                     &ComparePlayerMaxHeart::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a84f84, void (ComparePlayerMaxHeart::*)(),
                     &ComparePlayerMaxHeart::loadParams);

} // namespace uking::query
