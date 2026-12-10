// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetThroughCloseWeapon.h"

namespace uking::behavior {

void SetThroughCloseWeapon::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02c1b484u, static_cast<void*>(mActor), &mThroughParam);
#endif
}

void SetThroughCloseWeapon::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02c1b4c0u, static_cast<void*>(mActor), &mThroughParam);
#endif
}

BOTW_EXPORT(0x029da0dc, &SetThroughCloseWeapon::enter);
BOTW_EXPORT(0x029da0f0, &SetThroughCloseWeapon::leave);

} // namespace uking::behavior
