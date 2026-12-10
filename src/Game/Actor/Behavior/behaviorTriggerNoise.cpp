// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorTriggerNoise.h"

namespace uking::behavior {

void TriggerNoise::destroy(TriggerNoise* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029c8610u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void TriggerNoise::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c875cu, this);
    mIsFirstFrame = 1;
    mHasTriggered = 0;
    botw::abi::call<void>(0x029c9284u, this);
#endif
}

void TriggerNoise::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c8790u, this);
    if (mIsFirstFrame == 0 && mHasTriggered == 0) {
        botw::abi::call<void>(0x029c9218u, this);
        botw::abi::call<void>(0x029c8794u, this);
        mHasTriggered = 1;
    }
    mIsFirstFrame = 0;
#endif
}

BOTW_EXPORT(0x029e3144, &TriggerNoise::destroy);
BOTW_EXPORT(0x029e3030, &TriggerNoise::enter);
BOTW_EXPORT(0x029e3074, &TriggerNoise::calc);

} // namespace uking::behavior
