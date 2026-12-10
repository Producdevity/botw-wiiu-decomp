// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpDlgRestWpTimeR3.h"

namespace uking::behavior {

void SimpleAtvUnitOpDlgRestWpTimeR3::destroy(SimpleAtvUnitOpDlgRestWpTimeR3* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029dc024u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SimpleAtvUnitOpDlgRestWpTimeR3::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029dc4fcu, this);
    getStaticParam(&mLabelName3, "labelName3");
    getStaticParam(&mLabelName2, "labelName2");
#endif
}

BOTW_EXPORT(0x029dbd38, &SimpleAtvUnitOpDlgRestWpTimeR3::destroy);
BOTW_EXPORT(0x029dbd9c, &SimpleAtvUnitOpDlgRestWpTimeR3::loadParams);

} // namespace uking::behavior
