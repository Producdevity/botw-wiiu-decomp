// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCastleBarrierCollisionSpecify.h"

namespace uking::behavior {

bool CastleBarrierCollisionSpecify::init_(sead::Heap*) {
    mCallbackSlot = 0;
    mCallbackState = -1;
#if BOTW_GUEST_LAYOUT
    mCallbackFn = gptr<const void>::from_raw(0x029b3220u);
#endif
    return true;
}

BOTW_EXPORT(0x029b314c, &CastleBarrierCollisionSpecify::init_);

} // namespace uking::behavior
