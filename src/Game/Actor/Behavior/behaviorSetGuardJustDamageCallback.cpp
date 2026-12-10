// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetGuardJustDamageCallback.h"

namespace uking::behavior {

void SetGuardJustDamageCallback::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029d4d34u, this);
    getStaticParam(&mDamageParam, "Damage");
#endif
}

BOTW_EXPORT(0x029d5dd4, &SetGuardJustDamageCallback::loadParams);

} // namespace uking::behavior
