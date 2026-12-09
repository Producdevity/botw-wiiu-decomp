// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsCurrentAocFieldStage.h"

namespace uking::query {

s32 IsCurrentAocFieldStage::doQuery() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(0x10463ed1u);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a942c8, &IsCurrentAocFieldStage::doQuery);

} // namespace uking::query
