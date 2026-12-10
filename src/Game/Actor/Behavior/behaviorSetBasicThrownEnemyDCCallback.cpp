// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetBasicThrownEnemyDCCallback.h"

namespace uking::behavior {

void SetBasicThrownEnemyDCCallback::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0294f720u, static_cast<void*>(mActor), 4u, &mCallbackA);
    botw::abi::call<void>(0x0294f720u, static_cast<void*>(mActor), 1u, &mCallbackB);
    botw::abi::call<void>(0x0294f720u, static_cast<void*>(mActor), 3u, &mCallbackC);
#endif
}

void SetBasicThrownEnemyDCCallback::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0294f828u, static_cast<void*>(mActor), &mCallbackA);
    botw::abi::call<void>(0x0294f828u, static_cast<void*>(mActor), &mCallbackB);
    botw::abi::call<void>(0x0294f828u, static_cast<void*>(mActor), &mCallbackC);
#endif
}

BOTW_EXPORT(0x029d4110, &SetBasicThrownEnemyDCCallback::enter);
BOTW_EXPORT(0x029d416c, &SetBasicThrownEnemyDCCallback::leave);

} // namespace uking::behavior
