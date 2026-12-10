// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNeckRotateToPlayerAndNPC.h"

namespace uking::behavior {

void NeckRotateToPlayerAndNPC::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02950880u, static_cast<void*>(mActor));
#endif
}

BOTW_EXPORT(0x029c8364, &NeckRotateToPlayerAndNPC::leave);

} // namespace uking::behavior
