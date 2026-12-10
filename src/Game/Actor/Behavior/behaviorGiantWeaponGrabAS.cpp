// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantWeaponGrabAS.h"

namespace uking::behavior {

void GiantWeaponGrabAS::enter() {
    mIsGrabbing = 0;
    mFlag6d = 0;
}

void GiantWeaponGrabAS::leave() {
#if BOTW_GUEST_LAYOUT
    if (mIsGrabbing == 0)
        return;
    mIsGrabbing = 0;
    botw::abi::tail_call<void>(0x029bf874u, this);
#endif
}

BOTW_EXPORT(0x029bf3b0, &GiantWeaponGrabAS::enter);
BOTW_EXPORT(0x029bfa74, &GiantWeaponGrabAS::leave);

} // namespace uking::behavior
