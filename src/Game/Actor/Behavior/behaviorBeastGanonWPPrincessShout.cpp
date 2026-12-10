// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBeastGanonWPPrincessShout.h"

namespace uking::behavior {

void BeastGanonWPPrincessShout::destroy(BeastGanonWPPrincessShout* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029dcf60u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029b170c, &BeastGanonWPPrincessShout::destroy);

} // namespace uking::behavior
