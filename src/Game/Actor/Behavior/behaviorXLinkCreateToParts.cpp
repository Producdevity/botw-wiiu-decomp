// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorXLinkCreateToParts.h"

namespace uking::behavior {

void XLinkCreateToParts::destroy(XLinkCreateToParts* self, u32 flags) {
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

void XLinkCreateToParts::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029e4518u, this);
    getStaticParam(&mPartsName, "PartsName");
    getStaticParam(&mOffset, "Offset");
#endif
}

BOTW_EXPORT(0x029e4a80, &XLinkCreateToParts::destroy);
BOTW_EXPORT(0x029e4ae4, &XLinkCreateToParts::loadParams);

} // namespace uking::behavior
