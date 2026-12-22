// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCancelMessageSendToParts.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::behavior {

namespace detail = uking::action::detail;

CancelMessageSendToParts* CancelMessageSendToParts::construct(CancelMessageSendToParts* self,
                                                              const InitArg* arg) {
    if (!self) {
        self = static_cast<CancelMessageSendToParts*>(detail::allocObject(0x48u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x029c5f7cu, self, arg);
    const u32 actor_addr = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x10, 0x10179a3cu);
    detail::writeField<u8>(self, 0x30, 0u);
    detail::writeField<u32>(self, 0x28, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x34, 0x10179a04u);
    detail::writeField<u32>(self, 0x2c, 0x08000008u);
    detail::writeField<u32>(self, 0x34, 0x10179a1cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x38));
    detail::writeField<u32>(self, 0x44, 0u);
    return self;
}

void CancelMessageSendToParts::destroy(CancelMessageSendToParts* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, &self->mTargetHandle);
    botw::abi::call<void>(0x029c6038u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029b2944, &CancelMessageSendToParts::construct);
BOTW_EXPORT(0x029b2a70, &CancelMessageSendToParts::destroy);

} // namespace uking::behavior
