// Verified against Wii U v208.
#include "Game/Actor/Query/queryIsPlayerGrounded.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::query {

namespace {

template <u32 Function> bool checkPlayer() {
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    return botw::abi::call<u32>(Function, player.ptr()) != 0u;
}

} // namespace

s32 IsPlayerGrounded::doQuery() {
    constexpr u32 kIsOnGround = 0x02d3bc04u;
    constexpr u32 kIsClimbing = 0x02d3bd38u;
    constexpr u32 kIsRiding = 0x02d3f034u;
    return checkPlayer<kIsOnGround>() && !checkPlayer<kIsClimbing>() && !checkPlayer<kIsRiding>()
               ? 1
               : 0;
}

BOTW_EXPORT(0x02a9e944, &IsPlayerGrounded::doQuery);

} // namespace uking::query
