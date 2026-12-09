// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryBranchByDyeColor.h"

namespace uking::query {

s32 BranchByDyeColor::doQuery() {
#if BOTW_GUEST_LAYOUT
    s32 index = botw::abi::call<s32>(0x02e178d4u, 0);
    if (index >= 1 && index <= 15)
        return index;
    return 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a415d0, (&ksys::act::ai::Query::constructQuery<BranchByDyeColor, 0x10189840u>));
BOTW_EXPORT(0x02a41634, &ksys::act::ai::Query::destroyQueryDefault);
BOTW_EXPORT(0x02a41688, &BranchByDyeColor::doQuery);

} // namespace uking::query
