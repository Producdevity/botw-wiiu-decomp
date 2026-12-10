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

void SimpleAtvUnitOpenSimpleDialog::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* vtable = static_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 check_fn = static_cast<u32>(vtable[0x7cu / 4u]);
    if (botw::abi::call<s32>(check_fn, this) != 0)
        return;
    if (mIsOpened != 0 || mIsReady != 0)
        return;
    if (static_cast<f32>(mWaitTimer) > 0.0f)
        botw::abi::call<void>(0x0379241cu, &mWaitTimer, -1.0f);
    else
        botw::abi::call<void>(0x029dd1f8u, this);
#endif
}

BOTW_EXPORT(0x029dd380, &SimpleAtvUnitOpenSimpleDialog::calc);

} // namespace uking::behavior
