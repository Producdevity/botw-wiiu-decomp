// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsHorseNumMax.h"

namespace uking::query {

s32 IsHorseNumMax::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* horse_mgr = *botw::guest_to_host<gptr<void>>(0x1046d780u);
    const s32 count = botw::abi::call<s32>(0x03312354u, horse_mgr);
    return count >= 5 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a994e0, &IsHorseNumMax::doQuery);

} // namespace uking::query
