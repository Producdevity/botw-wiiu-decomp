// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorShowRandomMessage3D.h"

namespace uking::behavior {

void ShowRandomMessage3D::destroy(ShowRandomMessage3D* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029dab68u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void ShowRandomMessage3D::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029dac9cu, this);
    getStaticParam(&mRandomWidth, "RandomWidth");
#endif
}

BOTW_EXPORT(0x029db328, &ShowRandomMessage3D::destroy);
BOTW_EXPORT(0x029db380, &ShowRandomMessage3D::loadParams);

} // namespace uking::behavior
