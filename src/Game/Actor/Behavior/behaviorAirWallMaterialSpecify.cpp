// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAirWallMaterialSpecify.h"

namespace uking::behavior {

void AirWallMaterialSpecify::enter() {
#if BOTW_GUEST_LAYOUT
    mMaterialType = 3;
    botw::abi::tail_call<void>(0x029add28u, this);
#endif
}

BOTW_EXPORT(0x029addc0, &AirWallMaterialSpecify::enter);

} // namespace uking::behavior
