// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckHorseRegistered.h"

namespace uking::query {

s32 CheckHorseRegistered::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* horse_mgr = *botw::guest_to_host<gptr<void>>(0x1046d780u);
    const s32 count = botw::abi::call<s32>(0x03312354u, horse_mgr);
    return count > 0 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a640d8, &CheckHorseRegistered::doQuery);

} // namespace uking::query
