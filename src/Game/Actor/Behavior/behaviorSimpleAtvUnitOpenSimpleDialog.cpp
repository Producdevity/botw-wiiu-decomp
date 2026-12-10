// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenSimpleDialog.h"

namespace uking::behavior {

void SimpleAtvUnitOpenSimpleDialog::enter() {
#if BOTW_GUEST_LAYOUT
    if (mIsOpened != 0)
        return;
    const auto* vtbl = reinterpret_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 fn = static_cast<u32>(vtbl[0x84u / 4u]);
    botw::abi::call<void>(fn, this);
#endif
}

BOTW_EXPORT(0x029dd1dc, &SimpleAtvUnitOpenSimpleDialog::enter);

} // namespace uking::behavior
