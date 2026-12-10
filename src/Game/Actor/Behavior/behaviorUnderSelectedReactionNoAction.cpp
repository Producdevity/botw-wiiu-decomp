// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorUnderSelectedReactionNoAction.h"

namespace uking::behavior {

void UnderSelectedReactionNoAction::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029d4d34u, this);
    getStaticParam(&mReactionID, "ReactionID");
#endif
}

BOTW_EXPORT(0x029e3368, &UnderSelectedReactionNoAction::loadParams);

} // namespace uking::behavior
