// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGreatGoddesStatueLightEffect.h"

namespace uking::behavior {

void GreatGoddesStatueLightEffect::calc() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x029c01e4u, this) != 0)
        botw::abi::call<void>(0x0383ec68u, static_cast<void*>(mActor), 25u, 1u, 0u);
#endif
}

BOTW_EXPORT(0x029c0270, &GreatGoddesStatueLightEffect::calc);

} // namespace uking::behavior
