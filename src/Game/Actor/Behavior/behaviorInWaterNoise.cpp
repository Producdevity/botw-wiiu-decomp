// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorInWaterNoise.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct WaterActorView {
    BOTW_PAD(0x00, 0x437);
    u8 mInWaterPrev;
    u8 mInWater;
};
BOTW_CHECK_OFFSET(WaterActorView, mInWaterPrev, 0x437);
BOTW_CHECK_OFFSET(WaterActorView, mInWater, 0x438);
#endif
} // namespace

void InWaterNoise::destroy(InWaterNoise* self, u32 flags) {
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

void InWaterNoise::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const WaterActorView*>(static_cast<void*>(mActor));
    if (actor->mInWater != 0 || actor->mInWaterPrev == 0) {
        botw::abi::call<void>(0x029c9218u, this);
    } else {
        botw::abi::call<void>(0x029c9284u, this);
    }
    botw::abi::call<void>(0x029c8790u, this);
#endif
}

BOTW_EXPORT(0x029c421c, &InWaterNoise::destroy);
BOTW_EXPORT(0x029c4274, &InWaterNoise::calc);

} // namespace uking::behavior
