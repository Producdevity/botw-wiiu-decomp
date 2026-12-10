// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckStage.h"

namespace uking::query {

s32 CheckStage::doQuery() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(0x10463ecdu);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a7a928, &CheckStage::doQuery);

} // namespace uking::query
