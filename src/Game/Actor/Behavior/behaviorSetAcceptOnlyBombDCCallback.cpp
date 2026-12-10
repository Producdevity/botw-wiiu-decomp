// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetAcceptOnlyBombDCCallback.h"

namespace uking::behavior {

void SetAcceptOnlyBombDCCallback::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029d4ca0u, this);
    mAcceptBomb = *mAcceptBombParam;
    mAcceptRemoteBomb = *mAcceptRemoteBombParam;
#endif
}

BOTW_EXPORT(0x029d3054, &SetAcceptOnlyBombDCCallback::enter);

} // namespace uking::behavior
