// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayASWithBurnState.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::behavior {

namespace detail = uking::action::detail;

PlayASWithBurnState* PlayASWithBurnState::construct(PlayASWithBurnState* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PlayASWithBurnState*>(detail::allocObject(0x38u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x030ff6a0u, self, arg);
    detail::writeField<u32>(self, 0x10, 0x1017f1f0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0u);
    for (s32 off = 0x1c; off <= 0x2c; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    detail::writeField<u8>(self, 0x34, 0u);
    return self;
}

void PlayASWithBurnState::enter() {
#if BOTW_GUEST_LAYOUT
    const u32 state = botw::abi::call<u32>(0x029cdc84u, this);
    botw::abi::call<void>(0x029cda64u, this, state);
#endif
}

void PlayASWithBurnState::calc() {
#if BOTW_GUEST_LAYOUT
    const u32 state = botw::abi::call<u32>(0x029cdc84u, this);
    botw::abi::call<void>(0x029cda64u, this, state);
#endif
}

BOTW_EXPORT(0x029cd904, &PlayASWithBurnState::construct);
BOTW_EXPORT(0x029cddc8, &PlayASWithBurnState::enter);
BOTW_EXPORT(0x029cde00, &PlayASWithBurnState::calc);

} // namespace uking::behavior
