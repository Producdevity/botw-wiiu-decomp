// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorShowMessage3D.h"

namespace uking::behavior {

void ShowMessage3D::destroy(ShowMessage3D* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x02b565bcu, &self->mMessageCtrl, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void ShowMessage3D::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02b5698cu, &mMessageCtrl);
#endif
}

BOTW_EXPORT(0x029dab68, &ShowMessage3D::destroy);
BOTW_EXPORT(0x029dac94, &ShowMessage3D::calc);

} // namespace uking::behavior
