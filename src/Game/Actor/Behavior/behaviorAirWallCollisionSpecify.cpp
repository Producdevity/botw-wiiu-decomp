// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAirWallCollisionSpecify.h"

namespace uking::behavior {

void AirWallCollisionSpecify::enter() {
#if BOTW_GUEST_LAYOUT
    mCollisionType = 3;
    botw::abi::tail_call<void>(0x029ad7ccu, this);
#endif
}

BOTW_EXPORT(0x029ad8fc, &AirWallCollisionSpecify::enter);

} // namespace uking::behavior
