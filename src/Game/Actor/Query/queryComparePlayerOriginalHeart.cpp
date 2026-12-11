// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryComparePlayerOriginalHeart.h"

namespace uking::query {

s32 ComparePlayerOriginalHeart::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463f38u);
    if (!mgr)
        return 0;
    s32 life = botw::abi::call<s32>(0x02d49a54u, botw::guest_to_host<void>(mgr));
    const u32 mgr2 = *botw::guest_to_host<be<u32>>(0x10463f38u);
    const s32 max_life = botw::abi::call<s32>(0x02d49994u, botw::guest_to_host<void>(mgr2));
    if (life > max_life)
        life = max_life;
    return life >= static_cast<s32>(*mThreshold) ? 1 : 0;
#else
    return 0;
#endif
}

void ComparePlayerOriginalHeart::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void ComparePlayerOriginalHeart::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT(0x02a86168, &ComparePlayerOriginalHeart::doQuery);

BOTW_EXPORT_OVERLOAD(0x02a86200, void (ComparePlayerOriginalHeart::*)(const evfl::QueryArg&),
                     &ComparePlayerOriginalHeart::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a86244, void (ComparePlayerOriginalHeart::*)(),
                     &ComparePlayerOriginalHeart::loadParams);

} // namespace uking::query
