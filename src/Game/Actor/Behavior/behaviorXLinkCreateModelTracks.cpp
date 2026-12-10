// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorXLinkCreateModelTracks.h"

namespace uking::behavior {

void XLinkCreateModelTracks::destroy(XLinkCreateModelTracks* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029e4120u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void XLinkCreateModelTracks::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* vtbl = reinterpret_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 fn = static_cast<u32>(vtbl[0x84u / 4u]);
    botw::abi::call<void>(fn, this, &mTrackState);
    botw::abi::call<void>(0x029e44acu, this);
#endif
}

BOTW_EXPORT(0x029e4600, &XLinkCreateModelTracks::destroy);
BOTW_EXPORT(0x029e4658, &XLinkCreateModelTracks::enter);

} // namespace uking::behavior
