// Verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerTemperatureCondition.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::query {

s32 CheckPlayerTemperatureCondition::doQuery() {
    enum Condition : s32 { Condition_Hot = 0, Condition_Normal = 1, Condition_Cold = 2 };
    constexpr u32 kIsTakingDamage = 0x02af7518u;
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    if (!player.hasProc())
        return Condition_Normal;
    if (botw::abi::call<u32>(kIsTakingDamage, player.ptr(), 0) != 0u)
        return Condition_Hot;
    if (botw::abi::call<u32>(kIsTakingDamage, player.ptr(), 1) != 0u)
        return Condition_Cold;
    return Condition_Normal;
}

BOTW_EXPORT(0x02a721e0, &CheckPlayerTemperatureCondition::doQuery);

} // namespace uking::query
