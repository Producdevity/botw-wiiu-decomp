// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerParasailAltitude.h"

namespace uking::behavior {

void PlayerParasailAltitude::enter() {
#if BOTW_GUEST_LAYOUT
    mAltitude = 0.0f;
    botw::abi::call<void>(0x029cf2c0u, this);
    botw::abi::call<void>(0x029cf318u, this);
    if (static_cast<void*>(mRayCast) != nullptr) {
        botw::abi::call<void>(0x029cf3b4u, this);
        botw::abi::call<void>(0x029cf418u, this);
    }
    mIsActive = 1;
#endif
}

void PlayerParasailAltitude::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x034cc350u, static_cast<void*>(mRayCast));
    mAltitude = 0.0f;
    botw::abi::call<void>(0x029cf2c0u, this);
#endif
}

BOTW_EXPORT(0x029cf424, &PlayerParasailAltitude::enter);
BOTW_EXPORT(0x029cf648, &PlayerParasailAltitude::leave);

} // namespace uking::behavior
