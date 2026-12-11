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

XLinkCreateModelTracks* XLinkCreateModelTracks::construct(XLinkCreateModelTracks* self,
                                                          const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<XLinkCreateModelTracks*>(
            kOperatorNew, static_cast<u32>(sizeof(XLinkCreateModelTracks)));
    if (self) {
        botw::abi::call<void>(0x029e40bcu, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10184428u);
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029e458c, &XLinkCreateModelTracks::construct);

} // namespace uking::behavior
