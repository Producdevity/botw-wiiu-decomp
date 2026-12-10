// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnStateXLinkCreate.h"

namespace uking::behavior {

void OnStateXLinkCreate::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* vtable = static_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 check_fn = static_cast<u32>(vtable[0x74u / 4u]);
    if (botw::abi::call<s32>(check_fn, this) == 0)
        return;
    if (mKeyName.cstr()[0] == '\0')
        return;
    const auto* str_vtbl = static_cast<const be<u32>*>(static_cast<const void*>(mKeyName.mVtable));
    const u32 term_fn = static_cast<u32>(str_vtbl[0x1cu / 4u]);
    botw::abi::call<void>(term_fn, &mKeyName);
    botw::abi::call<void>(0x0383e968u, mActor.raw(), mKeyName.mStringTop.raw(), 2u, &mHandle[0]);
#endif
}

BOTW_EXPORT(0x029cc980, &OnStateXLinkCreate::enter);

} // namespace uking::behavior
