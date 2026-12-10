// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerTriggerNoise.h"

namespace uking::behavior {

void PlayerTriggerNoise::calc() {
#if BOTW_GUEST_LAYOUT
    if (mSkipTrigger != 0) {
        mSkipTrigger = 0;
        return;
    }
    botw::abi::tail_call<void>(0x0294e104u, static_cast<void*>(mActor), 1u, 0u, 0.0f);
#endif
}

BOTW_EXPORT(0x029cf884, &PlayerTriggerNoise::calc);

} // namespace uking::behavior
