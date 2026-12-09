// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsCurrentCDungeonStage.h"

namespace uking::query {

s32 IsCurrentCDungeonStage::doQuery() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(0x10463ec5u);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a94adc, &IsCurrentCDungeonStage::doQuery);

} // namespace uking::query
