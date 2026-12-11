// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryComparePlayerMaxStamina.h"

#include <cmath>
#include <limits>

namespace uking::query {

s32 ComparePlayerMaxStamina::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463f38u);
    if (!mgr)
        return 0;
    const f32 stamina_f = botw::abi::call<f32>(0x02d49e4cu, botw::guest_to_host<void>(mgr));
    s32 stamina = 0;
    if (std::isnan(stamina_f) || stamina_f <= -2147483648.0f)
        stamina = std::numeric_limits<s32>::min();
    else if (stamina_f >= 2147483648.0f)
        stamina = std::numeric_limits<s32>::max();
    else
        stamina = static_cast<s32>(stamina_f);
    const s32 q = stamina / 200;
    const s32 rem = stamina - q * 200;
    const s32 vessels = q + (rem > 0 ? 1 : 0);
    return vessels >= static_cast<s32>(*mThreshold) ? 1 : 0;
#else
    return 0;
#endif
}

void ComparePlayerMaxStamina::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void ComparePlayerMaxStamina::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT(0x02a85800, &ComparePlayerMaxStamina::doQuery);

BOTW_EXPORT_OVERLOAD(0x02a858a8, void (ComparePlayerMaxStamina::*)(const evfl::QueryArg&),
                     &ComparePlayerMaxStamina::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a858ec, void (ComparePlayerMaxStamina::*)(),
                     &ComparePlayerMaxStamina::loadParams);

} // namespace uking::query
