// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnStateXLinkCreate.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::behavior {

OnStateXLinkCreate* OnStateXLinkCreate::construct(OnStateXLinkCreate* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<OnStateXLinkCreate*>(action::detail::allocObject(0x3cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x030ff6a0u, self, arg);
    action::detail::writeField<u32>(self, 0x10, 0x1017eea8u);
    action::detail::writeField<u32>(self, 0x14, 0u);
    action::detail::writeField<u32>(self, 0x18, 0u);
    action::detail::writeField<u32>(self, 0x1c, 0x10263a00u);
    action::detail::writeField<u32>(self, 0x20, 0x10263910u);
    action::detail::writeField<u32>(self, 0x24, 0x10263a00u);
    action::detail::writeField<u32>(self, 0x28, 0x10263910u);
    for (s32 off = 0x2c; off <= 0x38; off += 4)
        action::detail::writeField<u32>(self, off, 0u);
    return self;
}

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

BOTW_EXPORT(0x029cc86c, &OnStateXLinkCreate::construct);
BOTW_EXPORT(0x029cc980, &OnStateXLinkCreate::enter);

} // namespace uking::behavior
