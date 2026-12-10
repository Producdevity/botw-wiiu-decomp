// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenDlgRnd3.h"

namespace uking::behavior {

void SimpleAtvUnitOpenDlgRnd3::destroy(SimpleAtvUnitOpenDlgRnd3* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029dcb94u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SimpleAtvUnitOpenDlgRnd3::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029dcc4cu, this);
    getStaticParam(&mLabelName2, "labelName2");
    getStaticParam(&mLabelName3, "labelName3");
#endif
}

BOTW_EXPORT(0x029dc8e8, &SimpleAtvUnitOpenDlgRnd3::destroy);
BOTW_EXPORT(0x029dc94c, &SimpleAtvUnitOpenDlgRnd3::loadParams);

} // namespace uking::behavior
