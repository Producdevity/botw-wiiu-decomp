// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsCurrentMainFieldDungeonStage.h"

namespace uking::query {

s32 IsCurrentMainFieldDungeonStage::doQuery() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(0x10463ec6u);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a952f0, &IsCurrentMainFieldDungeonStage::doQuery);

} // namespace uking::query
