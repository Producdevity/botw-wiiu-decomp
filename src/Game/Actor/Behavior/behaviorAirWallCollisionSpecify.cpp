// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAirWallCollisionSpecify.h"

namespace uking::behavior {

void AirWallCollisionSpecify::enter() {
#if BOTW_GUEST_LAYOUT
    mCollisionType = 3;
    botw::abi::tail_call<void>(0x029ad7ccu, this);
#endif
}

void AirWallCollisionSpecify::loadParams() {
#if BOTW_GUEST_LAYOUT
    callParamLookup(&mAirWallCollision, 0x030ff84cu, "AirWallCollision");
#endif
}

BOTW_EXPORT(0x029ad8fc, &AirWallCollisionSpecify::enter);
BOTW_EXPORT(0x029ad90c, &AirWallCollisionSpecify::loadParams);

} // namespace uking::behavior
