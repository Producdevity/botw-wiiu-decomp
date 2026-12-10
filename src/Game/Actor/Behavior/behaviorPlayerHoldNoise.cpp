// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerHoldNoise.h"

namespace uking::behavior {

void PlayerHoldNoise::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0294e104u, static_cast<void*>(mActor), 1, 0, 0.0f);
#endif
}

BOTW_EXPORT(0x029ce584, &PlayerHoldNoise::leave);

} // namespace uking::behavior
