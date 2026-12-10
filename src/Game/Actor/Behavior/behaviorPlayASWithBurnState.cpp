// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayASWithBurnState.h"

namespace uking::behavior {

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

BOTW_EXPORT(0x029cddc8, &PlayASWithBurnState::enter);
BOTW_EXPORT(0x029cde00, &PlayASWithBurnState::calc);

} // namespace uking::behavior
