// Verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerPullSwordFailEnd.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::query {

s32 CheckPlayerPullSwordFailEnd::doQuery() {
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    return player.hasProc() && botw::abi::call<u32>(0x02d40168u, player.ptr()) == 0u ? 1 : 0;
}

BOTW_EXPORT(0x02a6eaf0, &CheckPlayerPullSwordFailEnd::doQuery);

} // namespace uking::query
