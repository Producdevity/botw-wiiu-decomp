// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckTypeOfOwnedHorseForEvent.h"

namespace uking::query {

s32 CheckTypeOfOwnedHorseForEvent::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x1046d780u);
    if (!mgr)
        return 0;
    botw::GuestLocal<be<s32>> horse_type(0);
    botw::abi::call<void>(0x03318868u, botw::guest_to_host<void>(mgr), horse_type.ptr());
    return static_cast<s32>(*horse_type) == 6 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a7d4c0, &CheckTypeOfOwnedHorseForEvent::doQuery);

} // namespace uking::query
