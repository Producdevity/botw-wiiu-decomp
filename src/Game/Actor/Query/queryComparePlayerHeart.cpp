// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryComparePlayerHeart.h"

namespace uking::query {

s32 ComparePlayerHeart::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463f38u);
    if (!mgr)
        return 0;
    const s32 life = botw::abi::call<s32>(0x02d49a54u, botw::guest_to_host<void>(mgr));
    return life >= static_cast<s32>(*mThreshold) ? 1 : 0;
#else
    return 0;
#endif
}

void ComparePlayerHeart::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void ComparePlayerHeart::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT(0x02a845ac, &ComparePlayerHeart::doQuery);

BOTW_EXPORT_OVERLOAD(0x02a84614, void (ComparePlayerHeart::*)(const evfl::QueryArg&),
                     &ComparePlayerHeart::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a84658, void (ComparePlayerHeart::*)(), &ComparePlayerHeart::loadParams);

} // namespace uking::query
