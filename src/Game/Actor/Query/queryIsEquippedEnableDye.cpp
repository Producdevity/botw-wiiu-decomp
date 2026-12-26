// Verified against Wii U v208.
#include "Game/Actor/Query/queryIsEquippedEnableDye.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::query {

namespace {

u32 getDyeState() {
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    return botw::abi::call<u32>(0x02d3a9b4u, player.ptr());
}

} // namespace

s32 IsEquippedEnableDye::doQuery() {
    enum DyeState : u32 { DyeState_NoArmor = 0, DyeState_AllDyeable = 3 };
    switch (getDyeState()) {
    case DyeState_NoArmor:
        return 2;
    case DyeState_AllDyeable:
        return 0;
    default:
        return 1;
    }
}

BOTW_EXPORT(0x02a96f14, &IsEquippedEnableDye::doQuery);

} // namespace uking::query
