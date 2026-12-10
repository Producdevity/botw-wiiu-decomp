// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreate.h"

namespace uking::behavior {

void OnChangeXLinkCreate::enter() {
#if BOTW_GUEST_LAYOUT
    const u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x74u);
    botw::abi::tail_call<void>(fn, this);
#endif
}

BOTW_EXPORT(0x029caa58, &OnChangeXLinkCreate::enter);

} // namespace uking::behavior
